#include "MainWindow.h"

#include <QApplication>
#include <QCheckBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <exception>

#include "AppController.h"
#include "HourUtils.h"

namespace {

QString num(double value) {
    return QString::number(value, 'f', 2);
}

QString withUnit(double value, const QString& unit) {
    return QString("%1 %2").arg(num(value), unit);
}

QString hourText(int hour) {
    return QString("%1:00 (dia %2)")
        .arg(hourOfDay(hour), 2, 10, QLatin1Char('0'))
        .arg(dayOf(hour));
}

QString ruleName(Rule rule) {
    switch (rule) {
    case Rule::Limit:
        return QStringLiteral("Limite");
    case Rule::Night:
        return QStringLiteral("Nocturno");
    case Rule::Spike:
        return QStringLiteral("Pico");
    }
    return QString();
}

QString verdict(bool ok) {
    return ok ? QStringLiteral("cumple") : QStringLiteral("no cumple");
}

}  // namespace

MainWindow::MainWindow(AppController* controller, QWidget* parent)
    : QMainWindow(parent), controller_(controller) {
    setWindowTitle("EnergiaCampus - Monitoreo de consumo y alertas");

    auto* central = new QWidget(this);
    auto* root = new QHBoxLayout(central);

    // ---- Panel izquierdo: consultas y registro ----
    auto* left = new QVBoxLayout();

    auto* queries = new QGroupBox("Consultas", central);
    auto* queriesLayout = new QVBoxLayout(queries);
    auto addButton = [&](QPushButton*& button, const char* objectName, const QString& text) {
        button = new QPushButton(text, queries);
        button->setObjectName(objectName);
        queriesLayout->addWidget(button);
    };
    addButton(buildingsButton_, "buildingsButton", "Listar edificios");
    addButton(summaryButton_, "summaryButton", "Resumen de consumo");
    addButton(alertsButton_, "alertsButton", "Ver alertas");
    addButton(evaluateButton_, "evaluateButton", "Evaluar deteccion de anomalias");
    addButton(benchmarkButton_, "benchmarkButton", "Medir rendimiento (50 x 30)");
    addButton(compareButton_, "compareButton", "Comparar secuencial vs paralelo");
    parallelCheck_ = new QCheckBox("Usar analisis paralelo (QtConcurrent)", queries);
    parallelCheck_->setObjectName("parallelCheck");
    queriesLayout->addWidget(parallelCheck_);
    left->addWidget(queries);

    auto* dataGroup = new QGroupBox("Datos", central);
    auto* dataLayout = new QVBoxLayout(dataGroup);
    importButton_ = new QPushButton("Importar CSV...", dataGroup);
    importButton_->setObjectName("importButton");
    dataLayout->addWidget(importButton_);
    left->addWidget(dataGroup);

    auto* form = new QGroupBox("Registrar lectura", central);
    auto* formLayout = new QFormLayout(form);
    buildingEdit_ = new QLineEdit(form);
    buildingEdit_->setObjectName("buildingEdit");
    buildingEdit_->setPlaceholderText("ej. 5");
    hourEdit_ = new QLineEdit(form);
    hourEdit_->setObjectName("hourEdit");
    hourEdit_->setPlaceholderText("ej. 10 (0-23 = dia 1)");
    kwhEdit_ = new QLineEdit(form);
    kwhEdit_->setObjectName("kwhEdit");
    kwhEdit_->setPlaceholderText("ej. 7.5");
    formLayout->addRow("Edificio (id):", buildingEdit_);
    formLayout->addRow("Hora:", hourEdit_);
    formLayout->addRow("Consumo (kWh):", kwhEdit_);
    registerButton_ = new QPushButton("Registrar lectura", form);
    registerButton_->setObjectName("registerButton");
    resetButton_ = new QPushButton("Restaurar datos de ejemplo", form);
    resetButton_->setObjectName("resetButton");
    formLayout->addRow(registerButton_);
    formLayout->addRow(resetButton_);
    left->addWidget(form);
    left->addStretch();

    auto* leftPanel = new QWidget(central);
    leftPanel->setLayout(left);
    leftPanel->setFixedWidth(280);

    // ---- Panel derecho: banner, titulo, tabla y pie ----
    auto* right = new QVBoxLayout();
    bannerLabel_ = new QLabel(central);
    bannerLabel_->setObjectName("bannerLabel");
    bannerLabel_->setWordWrap(true);
    bannerLabel_->hide();

    titleLabel_ = new QLabel(central);
    titleLabel_->setObjectName("titleLabel");
    titleLabel_->setStyleSheet("font-size: 16px; font-weight: bold;");

    table_ = new QTableWidget(central);
    table_->setObjectName("resultsTable");
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setAlternatingRowColors(true);
    table_->horizontalHeader()->setStretchLastSection(true);
    table_->verticalHeader()->hide();

    footerLabel_ = new QLabel(central);
    footerLabel_->setObjectName("footerLabel");
    footerLabel_->setWordWrap(true);

    right->addWidget(bannerLabel_);
    right->addWidget(titleLabel_);
    right->addWidget(table_, 1);
    right->addWidget(footerLabel_);

    root->addWidget(leftPanel);
    root->addLayout(right, 1);
    setCentralWidget(central);

    // ---- Conexiones ----
    connect(buildingsButton_, &QPushButton::clicked, this, &MainWindow::showBuildings);
    connect(summaryButton_, &QPushButton::clicked, this, &MainWindow::showSummary);
    connect(alertsButton_, &QPushButton::clicked, this, &MainWindow::showAlerts);
    connect(evaluateButton_, &QPushButton::clicked, this, &MainWindow::showEvaluation);
    connect(benchmarkButton_, &QPushButton::clicked, this, &MainWindow::showBenchmark);
    connect(compareButton_, &QPushButton::clicked, this, &MainWindow::showComparison);
    connect(parallelCheck_, &QCheckBox::toggled, this, &MainWindow::onStrategyToggled);
    connect(registerButton_, &QPushButton::clicked, this, &MainWindow::onRegister);
    connect(kwhEdit_, &QLineEdit::returnPressed, this, &MainWindow::onRegister);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::onReset);
    connect(importButton_, &QPushButton::clicked, this, &MainWindow::onImport);
    showBuildings();
}

void MainWindow::showTable(const QString& title, const QStringList& headers,
                           const QList<QStringList>& rows, const QString& footer) {
    const int columns = static_cast<int>(headers.size());
    const int rowCount = static_cast<int>(rows.size());

    titleLabel_->setText(title);
    table_->clear();
    table_->setColumnCount(columns);
    table_->setHorizontalHeaderLabels(headers);
    table_->setRowCount(rowCount);
    for (int r = 0; r < rowCount; ++r) {
        for (int c = 0; c < columns; ++c) {
            table_->setItem(r, c, new QTableWidgetItem(rows[r].value(c)));
        }
    }
    table_->resizeColumnsToContents();
    table_->horizontalHeader()->setStretchLastSection(true);
    footerLabel_->setText(footer);
}

void MainWindow::showBanner(const QString& text, bool isError) {
    bannerLabel_->setProperty("error", isError);
    bannerLabel_->setStyleSheet(
        isError ? "background: #fdecea; color: #b71c1c; border: 1px solid #f5c6cb;"
                  " border-radius: 4px; padding: 6px;"
                : "background: #e8f5e9; color: #1b5e20; border: 1px solid #c8e6c9;"
                  " border-radius: 4px; padding: 6px;");
    bannerLabel_->setText(text);
    bannerLabel_->show();
}

void MainWindow::refresh() {
    switch (current_) {
    case View::Buildings:
        showBuildings();
        break;
    case View::Summary:
        showSummary();
        break;
    case View::Alerts:
        showAlerts();
        break;
    case View::Evaluation:
        showEvaluation();
        break;
    case View::Benchmark:
    case View::Comparison:
        break;  // no se vuelve a ejecutar solo
    }
}

void MainWindow::showBuildings() {
    current_ = View::Buildings;
    const EnergyCampus& campus = controller_->campus();

    QList<QStringList> rows;
    for (const Building& b : campus.buildings()) {
        rows.append({QString::number(b.id()), QString::fromStdString(b.name()),
                     num(b.hourlyLimitKwh()), QString::number(b.readingCount())});
    }
    showTable("Edificios del campus", {"Id", "Nombre", "Umbral horario (kWh)", "Lecturas"}, rows,
              QString("%1 edificios, %2 lecturas (%3).")
                  .arg(campus.buildingCount())
                  .arg(campus.readingCount())
                  .arg(controller_->sourceLabel()));
}

void MainWindow::showSummary() {
    current_ = View::Summary;
    const AnalysisResult analysis = controller_->analyze();

    QList<QStringList> rows;
    int position = 1;
    for (const BuildingSummary& s : analysis.summaries) {
        const QString peakAt = (s.peakHour < 0) ? QStringLiteral("-") : hourText(s.peakHour);
        rows.append({QString::number(position++), QString::fromStdString(s.name),
                     num(s.totalKwh), num(s.peakKwh), peakAt, withUnit(s.nightPercent, "%")});
    }
    showTable("Resumen de consumo (de mayor a menor)",
              {"#", "Edificio", "Total (kWh)", "Pico (kWh)", "Hora del pico", "Nocturno"}, rows,
              QString("Total del campus: %1 kWh | Estrategia: %2")
                  .arg(num(analysis.campusTotalKwh), controller_->strategyName()));
}

void MainWindow::showAlerts() {
    current_ = View::Alerts;

    QList<QStringList> rows;
    int critical = 0;
    for (const Alert& a : controller_->alerts()) {
        const Building* b = controller_->campus().findBuilding(a.building);
        const QString name =
            b ? QString::fromStdString(b->name()) : QString::number(a.building);
        const bool night = (a.rule == Rule::Night);
        if (a.severity == Severity::Critical) {
            ++critical;
        }
        rows.append({a.severity == Severity::Critical ? QStringLiteral("Critica")
                                                      : QStringLiteral("Advertencia"),
                     name, ruleName(a.rule),
                     night ? QStringLiteral("00:00 - 05:59") : hourText(a.hour),
                     withUnit(a.value, night ? "%" : "kWh"),
                     withUnit(a.reference, night ? "%" : "kWh")});
    }
    showTable("Alertas (las criticas primero)",
              {"Severidad", "Edificio", "Regla", "Cuando", "Valor", "Referencia"}, rows,
              QString("%1 alertas (%2 criticas).").arg(rows.size()).arg(critical));
}

void MainWindow::showEvaluation() {
    current_ = View::Evaluation;
    if (!controller_->hasReference()) {
        QList<QStringList> noRef;
        noRef.append({"Alertas generadas", QString::number(controller_->alerts().size()), "-"});
        showTable("Evaluacion de la deteccion de anomalias", {"Indicador", "Valor", "Meta"}, noRef,
                  "Los datos importados no tienen anomalias de referencia: no se calculan I1 ni I2.");
        return;
    }
    const DetectionMetrics m = controller_->evaluateDetection();

    QList<QStringList> rows;
    rows.append({"Anomalias inyectadas", QString::number(m.injected), "-"});
    rows.append({"Anomalias detectadas", QString::number(m.detected), "-"});
    rows.append({"Tasa de deteccion (I1)", withUnit(m.detectionRate, "%"), ">= 90 %"});
    rows.append({"Pares (edificio, regla) con alerta", QString::number(m.alertPairs), "-"});
    rows.append({"Falsos positivos (I2)",
                 QString("%1 (%2)").arg(m.falsePositives).arg(withUnit(m.falsePositiveRate, "%")),
                 "<= 20 %"});

    showTable("Evaluacion de la deteccion de anomalias", {"Indicador", "Valor", "Meta"}, rows,
              QString("I1: %1 | I2: %2")
                  .arg(verdict(m.detectionRate >= 90.0), verdict(m.falsePositiveRate <= 20.0)));
}

void MainWindow::showBenchmark() {
    current_ = View::Benchmark;
    const BenchmarkResult r = controller_->runBenchmark(50, 30, 5);
    const double megabytes = static_cast<double>(r.bytes) / (1024.0 * 1024.0);

    QList<QStringList> rows;
    rows.append({"Edificios x dias", QString("%1 x %2").arg(r.buildings).arg(r.days), "-"});
    rows.append({"Lecturas analizadas", QString::number(r.readings), "-"});
    rows.append({"Corridas", QString::number(r.iterations), "-"});
    rows.append({"Tiempo medio", withUnit(r.meanMs, "ms"), "-"});
    rows.append({"Tiempo mediana (I3)", withUnit(r.medianMs, "ms"), "< 100 ms"});
    rows.append({"Memoria del campus (I4)", withUnit(megabytes, "MB"), "< 1 MB"});

    showTable("Rendimiento (linea base monohilo)", {"Indicador", "Valor", "Meta"}, rows,
              QString("I3: %1 | I4: %2")
                  .arg(verdict(r.medianMs < 100.0), verdict(megabytes < 1.0)));
}

void MainWindow::showComparison() {
    current_ = View::Comparison;

    QList<QStringList> rows;
    bool allEquivalent = true;

    QApplication::setOverrideCursor(Qt::WaitCursor);
    try {
        for (const StrategyBenchmarkResult& r : controller_->compareStrategies()) {
            allEquivalent = allEquivalent && r.equivalent;
            rows.append({QString("%1 x %2").arg(r.buildings).arg(r.days),
                         QString::number(r.readings), num(r.sequentialMs), num(r.parallelMs),
                         QString("%1x").arg(num(r.speedup)), QString::number(r.threads),
                         r.equivalent ? QStringLiteral("si") : QStringLiteral("NO")});
        }
    } catch (const std::exception& e) {
        QApplication::restoreOverrideCursor();
        showBanner(QString("No se pudo ejecutar la comparacion: %1").arg(QString::fromUtf8(e.what())),
                   true);
        return;
    }
    QApplication::restoreOverrideCursor();

    showTable("Secuencial vs paralelo (Qt Concurrent)",
              {"Edificios x dias", "Lecturas", "Secuencial (ms)", "Paralelo (ms)", "Speedup",
               "Hilos", "Resultados identicos"},
              rows,
              QString("Mediana de 5 corridas por estrategia, con 1 calentamiento. "
                      "Speedup = secuencial / paralelo. Resultados identicos: %1.")
                  .arg(allEquivalent ? QStringLiteral("si") : QStringLiteral("NO")));
}

void MainWindow::onRegister() {
    const RegisterResult result = controller_->registerReading(
        buildingEdit_->text(), hourEdit_->text(), kwhEdit_->text());
    showBanner(result.message, !result.ok);
    if (result.ok) {
        kwhEdit_->clear();
        refresh();
    }
}

void MainWindow::onReset() {
    controller_->resetSample();
    showBanner("Datos de ejemplo restaurados.", false);
    refresh();
}

void MainWindow::onImport() {
    const QString path = QFileDialog::getOpenFileName(
        this, "Importar campus desde CSV", QString(),
        "Archivos CSV (*.csv);;Todos los archivos (*)");
    if (path.isEmpty()) {
        return;  // el usuario cancelo
    }
    const ActionResult result = controller_->importCsv(path);
    showBanner(result.message, !result.ok);
    if (result.ok) {
        showBuildings();
    }
}

void MainWindow::onStrategyToggled(bool checked) {
    controller_->setParallel(checked);
    showBanner(QString("Estrategia de analisis: %1.").arg(controller_->strategyName()), false);
    refresh();
}