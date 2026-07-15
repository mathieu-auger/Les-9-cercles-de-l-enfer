#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class StartDialog : public QDialog {
    Q_OBJECT

public:
    explicit StartDialog(QWidget* parent = nullptr);
    ~StartDialog();
    StartDialog(const StartDialog& other) = delete;
    StartDialog& operator=(const StartDialog& other) = delete;

private slots:
    void onStartClicked();

private:
    QLabel*      _label;
    QLineEdit*   _portInput;
    QPushButton* _startButton;

    void setupUi();
};