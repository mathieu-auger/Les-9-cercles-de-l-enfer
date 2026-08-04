#pragma once

#include <QDialog>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QTabWidget>

#include "LPTF_Analysis/LPTF_Analysis.hpp"

class AnalysisDialog : public QDialog {
    Q_OBJECT

public:
    explicit AnalysisDialog(const std::string& text,
                            QWidget* parent = nullptr);
    AnalysisDialog(const AnalysisDialog& other) = delete;
    AnalysisDialog& operator=(const AnalysisDialog& other) = delete;
    ~AnalysisDialog();

private:
    LPTF_Analysis _analysis;
    QTabWidget*   _tabs;
    QPushButton*  _closeButton;

    void setupUi(const AnalysisResult& result);
    QTextEdit* createResultTab(const std::vector<std::string>& items,
                               const QString& emptyMessage);
};