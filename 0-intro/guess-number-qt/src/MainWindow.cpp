#include "MainWindow.h"
#include <algorithm>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Guess the Number");
    setMinimumSize(520, 430);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(36, 30, 36, 30);
    root->setSpacing(16);

    titleLabel_ = new QLabel("GUESS THE NUMBER");
    titleLabel_->setObjectName("title");
    subtitleLabel_ = new QLabel("Find the hidden number before your attempts run out.");
    subtitleLabel_->setObjectName("subtitle");
    statusLabel_ = new QLabel;
    statusLabel_->setObjectName("status");
    statusLabel_->setWordWrap(true);
    rangeLabel_ = new QLabel;
    attemptsLabel_ = new QLabel;
    progressBar_ = new QProgressBar;
    progressBar_->setTextVisible(false);

    auto* form = new QFormLayout;
    maxNumberSpin_ = new QSpinBox;
    maxNumberSpin_->setRange(20, 10000);
    maxNumberSpin_->setValue(100);
    form->addRow("Number range: 1–", maxNumberSpin_);

    guessEdit_ = new QLineEdit;
    guessEdit_->setPlaceholderText("Enter your guess…");
    guessEdit_->setValidator(new QIntValidator(1, 10000, guessEdit_));
    guessEdit_->setObjectName("guessEdit");
    form->addRow("Your guess", guessEdit_);

    auto* buttons = new QHBoxLayout;
    guessButton_ = new QPushButton("Check guess");
    newGameButton_ = new QPushButton("New game");
    giveUpButton_ = new QPushButton("Reveal");
    buttons->addWidget(guessButton_);
    buttons->addWidget(newGameButton_);
    buttons->addWidget(giveUpButton_);

    root->addWidget(titleLabel_);
    root->addWidget(subtitleLabel_);
    root->addSpacing(8);
    root->addWidget(statusLabel_);
    root->addWidget(rangeLabel_);
    root->addWidget(attemptsLabel_);
    root->addWidget(progressBar_);
    root->addLayout(form);
    root->addLayout(buttons);
    root->addStretch();
    setCentralWidget(central);

    setStyleSheet(R"(
        QMainWindow { background: #101827; color: #edf2f7; }
        QLabel#title { color: #7dd3fc; font-size: 28px; font-weight: 800; letter-spacing: 2px; }
        QLabel#subtitle, QLabel { color: #cbd5e1; font-size: 14px; }
        QLabel#status { background: #1e293b; border: 1px solid #334155; border-radius: 14px; padding: 18px; color: #f8fafc; font-size: 17px; }
        QLineEdit, QSpinBox { background: #0f172a; color: #f8fafc; border: 1px solid #475569; border-radius: 8px; padding: 10px; }
        QLineEdit:focus, QSpinBox:focus { border: 2px solid #38bdf8; }
        QPushButton { background: #0284c7; color: white; border: none; border-radius: 9px; padding: 11px 15px; font-weight: 700; }
        QPushButton:hover { background: #0ea5e9; }
        QPushButton:disabled { background: #334155; color: #94a3b8; }
        QProgressBar { background: #1e293b; border: none; border-radius: 6px; height: 10px; }
        QProgressBar::chunk { background: #38bdf8; border-radius: 6px; }
    )");

    connect(newGameButton_, &QPushButton::clicked, this, &MainWindow::startGame);
    connect(guessButton_, &QPushButton::clicked, this, &MainWindow::submitGuess);
    connect(giveUpButton_, &QPushButton::clicked, this, &MainWindow::giveUp);
    connect(guessEdit_, &QLineEdit::returnPressed, this, &MainWindow::submitGuess);
    connect(maxNumberSpin_, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::startGame);

    startGame();
}

void MainWindow::startGame() {
    maxNumber_ = maxNumberSpin_->value();
    resetRound();
    std::uniform_int_distribution<int> dist(1, maxNumber_);
    secret_ = dist(rng_);
    active_ = true;
    setMessage("A secret number is ready. Make your first guess!");
    updateUi();
    guessEdit_->setFocus();
}

void MainWindow::resetRound() {
    attempts_ = 0;
    guessEdit_->clear();
}

void MainWindow::submitGuess() {
    if (!active_) return;
    bool ok = false;
    const int guess = guessEdit_->text().toInt(&ok);
    if (!ok || guess < 1 || guess > maxNumber_) {
        setMessage(QString("Please enter an integer from 1 to %1.").arg(maxNumber_));
        return;
    }
    ++attempts_;
    if (guess == secret_) {
        active_ = false;
        setMessage(QString("🎉 Correct! The number was %1. You solved it in %2 attempt(s)!").arg(secret_).arg(attempts_), true);
    } else if (guess < secret_) {
        setMessage("Too low. Try a larger number.");
    } else {
        setMessage("Too high. Try a smaller number.");
    }
    guessEdit_->clear();
    updateUi();
}

void MainWindow::giveUp() {
    if (!active_) return;
    active_ = false;
    setMessage(QString("The hidden number was %1. Start a new game to try again.").arg(secret_));
    updateUi();
}

void MainWindow::setMessage(const QString& text, bool success) {
    statusLabel_->setText(text);
    statusLabel_->setStyleSheet(success
        ? "background:#14532d; border:1px solid #22c55e; border-radius:14px; padding:18px; color:#f0fdf4; font-size:17px;"
        : "background:#1e293b; border:1px solid #334155; border-radius:14px; padding:18px; color:#f8fafc; font-size:17px;");
}

void MainWindow::updateUi() {
    rangeLabel_->setText(QString("Range: 1–%1").arg(maxNumber_));
    attemptsLabel_->setText(QString("Attempts used: %1").arg(attempts_));
    progressBar_->setRange(0, 10);
    progressBar_->setValue(std::min(attempts_, 10));
    guessButton_->setEnabled(active_);
    giveUpButton_->setEnabled(active_);
    guessEdit_->setEnabled(active_);
}
