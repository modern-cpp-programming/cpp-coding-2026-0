#pragma once
#include <QMainWindow>
#include <random>

class QLabel;
class QLineEdit;
class QPushButton;
class QProgressBar;
class QSpinBox;

class MainWindow final : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void startGame();
    void submitGuess();
    void giveUp();

private:
    void resetRound();
    void updateUi();
    void setMessage(const QString& text, bool success = false);

    QLabel* titleLabel_{};
    QLabel* subtitleLabel_{};
    QLabel* statusLabel_{};
    QLabel* attemptsLabel_{};
    QLabel* rangeLabel_{};
    QLineEdit* guessEdit_{};
    QPushButton* guessButton_{};
    QPushButton* newGameButton_{};
    QPushButton* giveUpButton_{};
    QProgressBar* progressBar_{};
    QSpinBox* maxNumberSpin_{};

    std::mt19937 rng_{std::random_device{}()};
    int secret_{0};
    int attempts_{0};
    int maxNumber_{100};
    bool active_{false};
};
