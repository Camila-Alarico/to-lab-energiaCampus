#include <QtTest>

#include <QFile>
#include <QTemporaryDir>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AlertEngine.h"
#include "AlertRules.h"
#include "CsvCampusAdapter.h"
#include "Evaluation.h"
#include "SampleData.h"

namespace {

// Regla de prueba: una alerta por edificio con lecturas.
// Demuestra que una regla nueva se agrega sin modificar AlertEngine.
class EveryBuildingRule final : public IAlertRule {
public:
    Rule kind() const override { return Rule::Limit; }
    std::string name() const override { return "Regla de prueba"; }
    void evaluate(const Building& building, const BuildingSummary& summary,
                  std::vector<Alert>& out) const override {
        out.push_back({building.id(), -1, Rule::Limit, Severity::Warning, summary.totalKwh, 0.0});
    }
};

Result<EnergyCampus> parseText(const std::string& text) {
    std::istringstream in(text);
    return CsvCampusAdapter::parse(in);
}

// Escenario independiente del campus de ejemplo: 6 edificios con perfil plano (nivel B de dia,
// 0.6 B en horas de baja carga). 'm' es la magnitud relativa AL UMBRAL de cada regla:
//  - Limite  (edificio 1, 12:00): lectura = umbral * (1 + m)
//  - Pico    (edificio 2, 15:00): lectura = 1.8 B * (1 + m)   [1.8 B = 2 x promedio del edificio]
//  - Nocturno (edificio 3, 00:00-05:59): nivel = (4.3/6) B * (1 + m)   [20 % del consumo]
// Con m < 0 la anomalia queda justo bajo el umbral (control).
EnergyCampus buildScenario(double m, std::vector<InjectedAnomaly>& injected) {
    const double base[] = {20.0, 35.0, 50.0, 25.0, 40.0, 60.0};

    EnergyCampus campus;
    for (int i = 0; i < 6; ++i) {
        const double b = base[i];
        const double limit = (i == 1) ? 3.0 * b : 1.1 * b;  // edificio 2: el pico no cruza el limite
        const int id = campus.addBuilding("Edificio " + std::to_string(i + 1), limit);

        for (int h = 0; h < 24; ++h) {
            const bool day = (h >= 6 && h <= 21);
            double kwh = day ? b : 0.6 * b;
            if (i == 0 && h == 12) {
                kwh = limit * (1.0 + m);
            }
            if (i == 1 && h == 15) {
                kwh = 1.8 * b * (1.0 + m);
            }
            if (i == 2 && h <= 5) {
                kwh = (4.3 / 6.0) * b * (1.0 + m);
            }
            campus.addReading(id, h, kwh);
        }
    }
    injected = {{1, Rule::Limit}, {2, Rule::Spike}, {3, Rule::Night}};
    return campus;
}

}  // namespace

class TestLab11Model : public QObject {
    Q_OBJECT

private slots:
    // ---------- Reglas polimorficas ----------

    void motorPorDefectoTresReglas() {
        const AlertEngine engine;
        QCOMPARE(engine.ruleCount(), std::size_t{3});
    }

    void limiteConFactorCriticoPropio() {
        Building b(1, "A", 10.0);
        b.addReading(10, 13.0);
        const BuildingSummary s = ConsumptionAnalyzer::summarize(b);

        std::vector<Alert> strict;
        std::vector<Alert> relaxed;
        LimitRule().evaluate(b, s, strict);     // factor 1.25: 13 > 12.5 -> Critica
        LimitRule(2.0).evaluate(b, s, relaxed);  // factor 2.0:  13 <= 20  -> Advertencia

        QCOMPARE(strict.size(), std::size_t{1});
        QCOMPARE(relaxed.size(), std::size_t{1});
        QVERIFY(strict[0].severity == Severity::Critical);
        QVERIFY(relaxed[0].severity == Severity::Warning);
    }

    void parametrosInvalidosLanzanExcepcion() {
        QVERIFY_EXCEPTION_THROWN(LimitRule(0.5), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(LimitRule(std::nan("")), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(NightRule(0.0), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(NightRule(101.0), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(SpikeRule(1.0), std::invalid_argument);
    }

    void motorConReglaPersonalizada() {
        std::vector<std::unique_ptr<IAlertRule>> rules;
        rules.push_back(std::make_unique<SpikeRule>(3.0));
        const AlertEngine engine(std::move(rules));

        QCOMPARE(engine.ruleCount(), std::size_t{1});
        const auto alerts = engine.evaluate(buildSampleCampus());
        QCOMPARE(alerts.size(), std::size_t{1});
        QVERIFY(alerts[0].rule == Rule::Spike);
        QCOMPARE(alerts[0].building, 3);  // Auditorio
    }

    void reglaNuevaSinModificarElMotor() {
        AlertEngine engine(std::vector<std::unique_ptr<IAlertRule>>{});
        QCOMPARE(engine.ruleCount(), std::size_t{0});

        const EnergyCampus campus = buildSampleCampus();
        QVERIFY(engine.evaluate(campus).empty());

        engine.addRule(std::make_unique<EveryBuildingRule>());
        QCOMPARE(engine.evaluate(campus).size(), std::size_t{6});
    }

    void reglaNulaRechazada() {
        AlertEngine engine;
        QVERIFY_EXCEPTION_THROWN(engine.addRule(nullptr), std::invalid_argument);

        std::vector<std::unique_ptr<IAlertRule>> rules;
        rules.push_back(nullptr);
        QVERIFY_EXCEPTION_THROWN(AlertEngine(std::move(rules)), std::invalid_argument);
    }

    // ---------- Adapter CSV ----------

    void csvValidoConBomCrlfComentariosYVacios() {
        const std::string text =
            "\xEF\xBB\xBF"
            "edificio,umbral_kwh,hora,kwh\r\n"
            "# comentario\r\n"
            "\r\n"
            "A,10,0,5\r\n"
            " A , 10 ,1, 6.5 \r\n"
            "B,20,0,7\r\n";

        const auto r = parseText(text);
        QVERIFY2(r.ok(), r.error().c_str());

        const EnergyCampus& campus = r.value();
        QCOMPARE(campus.buildingCount(), std::size_t{2});
        QCOMPARE(campus.readingCount(), std::size_t{3});
        QVERIFY(campus.findBuilding(1)->name() == "A");
        QCOMPARE(campus.findBuilding(1)->hourlyLimitKwh(), 10.0);
        QCOMPARE(campus.findBuilding(1)->readings()[1].kwh, 6.5);
    }

    void csvInvalido_data() {
        const QString header = "edificio,umbral_kwh,hora,kwh\n";
        QTest::addColumn<QString>("csv");
        QTest::addColumn<QString>("esperado");

        QTest::newRow("archivo vacio") << QString("") << QString("vacio");
        QTest::newRow("solo encabezado") << header << QString("no contiene lecturas");
        QTest::newRow("encabezado incorrecto")
            << QString("nombre,umbral,hora,consumo\nA,10,0,5\n")
            << QString("Linea 1: encabezado invalido");
        QTest::newRow("columnas de menos")
            << header + "A,10,0\n" << QString("Linea 2: se esperaban 4 columnas y hay 3");
        QTest::newRow("nombre vacio")
            << header + ",10,0,5\n" << QString("nombre del edificio esta vacio");
        QTest::newRow("umbral cero") << header + "A,0,0,5\n" << QString("umbral invalido");
        QTest::newRow("umbral texto")
            << header + "A,abc,0,5\n" << QString("umbral invalido 'abc'");
        QTest::newRow("hora negativa") << header + "A,10,-1,5\n" << QString("hora invalida");
        QTest::newRow("hora decimal") << header + "A,10,1.5,5\n" << QString("hora invalida");
        QTest::newRow("consumo negativo")
            << header + "A,10,0,-3\n" << QString("consumo invalido");
        QTest::newRow("consumo con basura")
            << header + "A,10,0,12abc\n" << QString("consumo invalido");
        QTest::newRow("consumo infinito")
            << header + "A,10,0,inf\n" << QString("consumo invalido");
        QTest::newRow("umbral inconsistente")
            << header + "A,10,0,5\nA,12,1,5\n"
            << QString("Linea 3: el edificio 'A' ya se declaro con umbral 10");
        QTest::newRow("lectura duplicada")
            << header + "A,10,0,5\nA,10,0,6\n" << QString("lectura duplicada");
    }

    void csvInvalido() {
        QFETCH(QString, csv);
        QFETCH(QString, esperado);

        const auto r = parseText(csv.toStdString());
        QVERIFY(!r.ok());
        const QString error = QString::fromStdString(r.error());
        QVERIFY2(error.contains(esperado), qPrintable("Error obtenido: " + error));
    }

    void csvDesdeArchivo() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        QFile file(dir.filePath("campus.csv"));
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Text));
        file.write("edificio,umbral_kwh,hora,kwh\nA,10,0,5\nA,10,1,6\n");
        file.close();

        const CsvCampusAdapter adapter{std::filesystem::path(file.fileName().toStdWString())};
        const ICampusSource& source = adapter;  // se usa a traves de la interfaz Target
        const auto r = source.load();
        QVERIFY(r.ok());
        QCOMPARE(r.value().readingCount(), std::size_t{2});

        const CsvCampusAdapter missing{
            std::filesystem::path(dir.filePath("no_existe.csv").toStdWString())};
        const auto bad = missing.load();
        QVERIFY(!bad.ok());
        QVERIFY(QString::fromStdString(bad.error()).contains("No se pudo abrir"));
    }

    // ---------- Escenarios independientes (I1 e I2) ----------

    void escenariosIndependientes_data() {
        QTest::addColumn<double>("magnitud");
        QTest::addColumn<int>("detectadas");

        QTest::newRow("control -5 % (bajo el umbral)") << -0.05 << 0;
        QTest::newRow("+10 %") << 0.10 << 3;
        QTest::newRow("+25 %") << 0.25 << 3;
        QTest::newRow("+50 %") << 0.50 << 3;
    }

    void escenariosIndependientes() {
        QFETCH(double, magnitud);
        QFETCH(int, detectadas);

        std::vector<InjectedAnomaly> injected;
        const EnergyCampus campus = buildScenario(magnitud, injected);
        const AlertEngine engine;
        const DetectionMetrics m = Evaluation::evaluateDetection(engine.evaluate(campus), injected);

        qInfo().noquote()
            << QString("Escenario %1: I1 = %2 %, I2 = %3 %")
                   .arg(QString::fromUtf8(QTest::currentDataTag()))
                   .arg(m.detectionRate, 0, 'f', 1)
                   .arg(m.falsePositiveRate, 0, 'f', 1);

        QCOMPARE(m.injected, 3);
        QCOMPARE(m.detected, detectadas);
        QCOMPARE(m.falsePositives, 0);
        QCOMPARE(m.detectionRate, detectadas == 3 ? 100.0 : 0.0);
        QCOMPARE(m.falsePositiveRate, 0.0);
    }
};

QTEST_GUILESS_MAIN(TestLab11Model)
#include "test_lab11_model.moc"