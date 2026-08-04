#include "AnalysisDialog.hpp"

// ── Constructeur ─────────────────────────────────────────────────────────────
AnalysisDialog::AnalysisDialog(const std::string& text, QWidget* parent)
    : QDialog(parent)
    , _tabs(nullptr)
    , _closeButton(nullptr)
{
    setWindowTitle("Analyse des données");
    setMinimumSize(500, 400);


    AnalysisResult result = _analysis.analyze(text);

    setupUi(result);
}

// ── Destructeur ──────────────────────────────────────────────────────────────
AnalysisDialog::~AnalysisDialog() {}

// ── setupUi() ────────────────────────────────────────────────────────────────
void AnalysisDialog::setupUi(const AnalysisResult& result)
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Resumé du nombre d'éléments trouvés
    int total = result.phone_numbers.size()
              + result.email_addresses.size()
              + result.potential_passwords.size()
              + result.credit_card_numbers.size();

    QLabel* summaryLabel = new QLabel(
        "Éléments trouvés : " + QString::number(total), this
    );
    summaryLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    layout->addWidget(summaryLabel);

    // Onglets pour chaque type d'information
    _tabs = new QTabWidget(this);

    _tabs->addTab(
        createResultTab(result.phone_numbers,
                        "Aucun numéro de téléphone trouvé"),
        QString("Téléphones (%1)").arg(result.phone_numbers.size())
    );

    _tabs->addTab(
        createResultTab(result.email_addresses,
                        "Aucune adresse email trouvée"),
        QString("Emails (%1)").arg(result.email_addresses.size())
    );

    _tabs->addTab(
        createResultTab(result.potential_passwords,
                        "Aucun mot de passe trouvé"),
        QString("Mots de passe (%1)").arg(result.potential_passwords.size())
    );

    _tabs->addTab(
        createResultTab(result.credit_card_numbers,
                        "Aucun numéro de carte trouvé"),
        QString("Cartes (%1)").arg(result.credit_card_numbers.size())
    );

    layout->addWidget(_tabs);

    // Bouton de fermeture
    _closeButton = new QPushButton("Fermer", this);
    connect(_closeButton, &QPushButton::clicked, this, &QDialog::accept);
    layout->addWidget(_closeButton);
}

// ── createResultTab() ────────────────────────────────────────────────────────
QTextEdit* AnalysisDialog::createResultTab(
    const std::vector<std::string>& items,
    const QString& emptyMessage)
{
    QTextEdit* textEdit = new QTextEdit(this);
    textEdit->setReadOnly(true);

    if (items.empty()) {
        textEdit->setPlainText(emptyMessage);
        textEdit->setStyleSheet("color: gray;");
    } else {
        QString content;
        for (size_t i = 0; i < items.size(); i++) {
            content += QString::number(i + 1) + ". "
                     + QString::fromStdString(items[i]) + "\n";
        }
        textEdit->setPlainText(content);
    }

    return textEdit;
}