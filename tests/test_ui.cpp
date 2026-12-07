#include <QtTest>

#include <algorithm>
#include <cstddef>
#include <memory>

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>

#include "AppController.h"
#include "MainWindow.h"

class TestUi : public QObject {
    Q_OBJECT

private:
    std::unique_ptr<AppController> controller_;
    std::unique_ptr<MainWindow> window_;

    template <typename T>
    T* widget(const char* name) const {
        return window_->findChild<T*>(name);
    }

    void click(const char* buttonName) const { widget<QPushButton>(buttonName)->click(); }

    void submit(const QString& building, const QString& hour, const QString& kwh) const {
        widget<QLineEdit>("buildingEdit")->setText(building);
        widget<QLineEdit>("hourEdit")->setText(hour);
        widget<QLineEdit>("kwhEdit")->setText(kwh);
        click("registerButton");
    }

    QString bannerText() const { return widget<QLabel>("bannerLabel")->text(); }
    bool bannerIsError() const { return widget<QLabel>("bannerLabel")->property("error").toBool(); }
    int rows() const { return widget<QTableWidget>("resultsTable")->rowCount(); }

    QString tableText() const {
        const QTableWidget* table = widget<QTableWidget>("resultsTable");
        QString all;
        for (int r = 0; r < table->rowCount(); ++r) {
            for (int c = 0; c < table->columnCount(); ++c) {
                if (const QTableWidgetItem* item = table->item(r, c)) {
                    all += item->text() + "\n";
                }
            }
        }
        return all;
    }

private slots:
    void init() {
        controller_ = std::make_unique<AppController>();
        window_ = std::make_unique<MainWindow>(controller_.get());
    }

    void cleanup() {
        window_.reset();
        controller_.reset();
    }

    // CP-10: flujo Vista -> Controlador -> Modelo: ver alertas
    void cp10_verAlertas() {
        click("alertsButton");
        QVERIFY(widget<QLabel>("titleLabel")->text().contains("Alertas"));
        QVERIFY(tableText().contains("Laboratorios de computo"));
        QCOMPARE(rows(), 3);
    }

    // CP-11: entradas invalidas -> mensaje "Datos invalidos" y el campus no cambia
    void cp11_entradasInvalidas() {
        const std::size_t before = controller_->campus().readingCount();
        const double total = controller_->campusTotal();

        const QList<QStringList> cases = {
            {"abc", "3", "5"},  // no numerico
            {"99", "3", "5"},   // edificio inexistente
            {"1", "-3", "5"},   // hora negativa
            {"1", "3", "-5"},   // consumo negativo
        };
        for (const QStringList& c : cases) {
            submit(c[0], c[1], c[2]);
            QVERIFY(!widget<QLabel>("bannerLabel")->isHidden());
            QVERIFY(bannerText().contains("Datos invalidos"));
            QVERIFY(bannerIsError());
            QCOMPARE(controller_->campus().readingCount(), before);
            QCOMPARE(controller_->campusTotal(), total);
        }
    }

    // CP-12: registrar 7.5 kWh en el edificio 5, hora 10
    void cp12_registrarLectura() {
        submit("5", "10", "7.5");
        QVERIFY(bannerText().contains("Lectura registrada"));
        QVERIFY(!bannerIsError());
        QVERIFY(widget<QLineEdit>("kwhEdit")->text().isEmpty());

        const Building* b = controller_->campus().findBuilding(5);
        QVERIFY(b != nullptr);
        const auto& readings = b->readings();
        const auto it = std::find_if(readings.begin(), readings.end(),
                                     [](const Reading& r) { return r.hour == 10; });
        QVERIFY(it != readings.end());
        QCOMPARE(it->kwh, 7.5);
        QCOMPARE(controller_->campus().readingCount(), std::size_t{144});  // reemplaza, no agrega
    }

    // CP-14 (parte automatizable): las 5 tareas de usabilidad se completan desde la interfaz.
    // La observacion con 5 companeros sigue siendo manual.
    void cp14_cincoTareasDesdeLaInterfaz() {
        click("buildingsButton");  // tarea 1: listar edificios
        QCOMPARE(rows(), 6);

        click("summaryButton");  // tarea 2: resumen de consumo
        QCOMPARE(rows(), 6);
        QVERIFY(tableText().contains("Biblioteca"));

        click("alertsButton");  // tarea 3: ver alertas
        QCOMPARE(rows(), 3);

        submit("6", "14", "16");  // tarea 4: registrar una lectura
        QVERIFY(bannerText().contains("Lectura registrada"));

        click("evaluateButton");  // tarea 5: evaluar la deteccion
        QCOMPARE(rows(), 5);
        QVERIFY(tableText().contains("100.00 %"));
    }
};

QTEST_MAIN(TestUi)
#include "test_ui.moc"