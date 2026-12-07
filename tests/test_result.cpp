#include <QtTest>

#include <stdexcept>
#include <string>

#include "Result.h"

namespace {
Result<int> parsePositive(int n) {
    if (n <= 0) {
        return Result<int>::failure("debe ser positivo");
    }
    return Result<int>::success(n);
}
}  // namespace

class TestResult : public QObject {
    Q_OBJECT

private slots:
    void exito() {
        auto r = parsePositive(5);
        QVERIFY(r.ok());
        QCOMPARE(r.value(), 5);
        QVERIFY(r.error().empty());
    }

    void fallo() {
        auto r = parsePositive(-1);
        QVERIFY(!r);
        QVERIFY(r.error() == "debe ser positivo");
        QVERIFY_EXCEPTION_THROWN(r.value(), std::logic_error);
    }

    void mapConLambda() {
        const auto doubled = parsePositive(4).map([](int x) { return x * 2.5; });
        QVERIFY(doubled.ok());
        QCOMPARE(doubled.value(), 10.0);

        const auto bad = parsePositive(0).map([](int x) { return x * 2.5; });
        QVERIFY(!bad.ok());
        QVERIFY(bad.error() == "debe ser positivo");
    }
};

QTEST_APPLESS_MAIN(TestResult)
#include "test_result.moc"