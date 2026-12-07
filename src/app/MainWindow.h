#pragma once

#include <QList>
#include <QMainWindow>
#include <QString>
#include <QStringList>

class AppController;
class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(AppController* controller, QWidget* parent = nullptr);

private slots:
    void showBuildings();
    void showSummary();
    void showAlerts();
    void showEvaluation();
    void showBenchmark();
    void showComparison();
    void onRegister();
    void onReset();
    void onImport();
    void onStrategyToggled(bool checked);

private:
    enum class View { Buildings, Summary, Alerts, Evaluation, Benchmark, Comparison };

    void showTable(const QString& title, const QStringList& headers,
                   const QList<QStringList>& rows, const QString& footer = QString());
    void showBanner(const QString& text, bool isError);
    void refresh();

    AppController* controller_;
    View current_ = View::Buildings;

    QLabel* bannerLabel_ = nullptr;
    QLabel* titleLabel_ = nullptr;
    QLabel* footerLabel_ = nullptr;
    QTableWidget* table_ = nullptr;
    QLineEdit* buildingEdit_ = nullptr;
    QLineEdit* hourEdit_ = nullptr;
    QLineEdit* kwhEdit_ = nullptr;
    QPushButton* buildingsButton_ = nullptr;
    QPushButton* summaryButton_ = nullptr;
    QPushButton* alertsButton_ = nullptr;
    QPushButton* evaluateButton_ = nullptr;
    QPushButton* benchmarkButton_ = nullptr;
    QPushButton* compareButton_ = nullptr;
    QCheckBox* parallelCheck_ = nullptr;
    QPushButton* registerButton_ = nullptr;
    QPushButton* resetButton_ = nullptr;
    QPushButton* importButton_ = nullptr;
};