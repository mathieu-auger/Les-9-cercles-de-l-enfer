#include "StartDialog.hpp"
#include "MainWindow.hpp"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QIntValidator>

// ── Constructeur ─────────────────────────────────────────────────────────────
StartDialog::StartDialog(QWidget* parent)
    : QDialog(parent)
    , _label(nullptr)
    , _portInput(nullptr)
    , _startButton(nullptr)
{
    setWindowTitle("Serveur — Démarrage");
    setFixedSize(300, 120);
    setupUi();
}

// ── Destructeur ──────────────────────────────────────────────────────────────
StartDialog::~StartDialog() {}

// ── setupUi() ────────────────────────────────────────────────────────────────
void StartDialog::setupUi()
{
    // Label
    _label = new QLabel("Port d'écoute :", this);

    // Champ de saisie du port
    // QIntValidator limite la saisie aux entiers entre 1 et 65535
    _portInput = new QLineEdit(this);
    _portInput->setPlaceholderText("ex: 9090");
    _portInput->setValidator(new QIntValidator(1, 65535, this));
    _portInput->setText("9090");

    // Bouton démarrer
    _startButton = new QPushButton("Démarrer le serveur", this);

    // Layout horizontal pour label + input
    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->addWidget(_label);
    inputLayout->addWidget(_portInput);

    // Layout vertical principal
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(inputLayout);
    mainLayout->addWidget(_startButton);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // Connexion signal → slot
    // Quand le bouton est cliqué, on appelle onStartClicked()
    connect(_startButton, &QPushButton::clicked,
            this, &StartDialog::onStartClicked);

    // Même chose si l'utilisateur appuie sur Entrée dans le champ
    connect(_portInput, &QLineEdit::returnPressed,
            this, &StartDialog::onStartClicked);
}

// ── onStartClicked() ─────────────────────────────────────────────────────────
void StartDialog::onStartClicked()
{
    // Vérifier que le champ n'est pas vide
    if (_portInput->text().isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un port.");
        return;
    }

    int port = _portInput->text().toInt();

    // Créer et afficher la fenêtre principale
    // On passe le port choisi au constructeur
    MainWindow* mainWindow = new MainWindow(port);
    mainWindow->show();

    // Fermer ce dialog
    close();
}