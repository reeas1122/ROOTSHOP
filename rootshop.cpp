// ============================================================
// 🐯 ROOTSHOP v12.0 - Édition ULTIMATE USER-FRIENDLY
// Interface simple et intuitive pour tous les acheteurs
// Auteur: bsuhb
// Licence: Commercial - Usage facile
// ============================================================

#include <QApplication>
#include <QMainWindow>
#include <QTabWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QProgressBar>
#include <QListWidget>
#include <QComboBox>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QThread>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QStyleFactory>
#include <QPalette>
#include <QColor>
#include <QFont>
#include <QTimer>
#include <QDebug>
#include <QAction>
#include <QGroupBox>
#include <QCryptographicHash>
#include <QInputDialog>
#include <cmath>
#include <QScrollBar>
#include <QTextCursor>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonObject>
#include <QJsonDocument>
#include <QCheckBox>

#include <iostream>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <chrono>
#include <curl/curl.h>
#include <sqlite3.h>

using namespace std;

// ============================================================
// CHIFFREMENT
// ============================================================

class CryptoManager {
public:
    static QString encrypt(const QString& data) {
        QByteArray key = QCryptographicHash::hash("USER_FRIENDLY_KEY", QCryptographicHash::Sha256);
        QByteArray bytes = data.toUtf8();
        for (int i = 0; i < bytes.size(); i++) {
            bytes[i] = bytes[i] ^ key[i % key.size()];
        }
        return bytes.toBase64();
    }

    static QString decrypt(const QString& data) {
        QByteArray key = QCryptographicHash::hash("USER_FRIENDLY_KEY", QCryptographicHash::Sha256);
        QByteArray bytes = QByteArray::fromBase64(data.toUtf8());
        for (int i = 0; i < bytes.size(); i++) {
            bytes[i] = bytes[i] ^ key[i % key.size()];
        }
        return QString(bytes);
    }
};

// ============================================================
// DATABASE MANAGER
// ============================================================

class DatabaseManager {
public:
    DatabaseManager() {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("rootshop.db");
        if (!db.open()) {
            qDebug() << "Erreur base de données:" << db.lastError().text();
        }
        initTables();
    }

    ~DatabaseManager() {
        if (db.isOpen()) {
            db.close();
        }
    }

    bool initTables() {
        QSqlQuery query;
        query.exec("CREATE TABLE IF NOT EXISTS usernames (id INTEGER PRIMARY KEY, username TEXT UNIQUE, platform TEXT, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS nitro (id INTEGER PRIMARY KEY, code TEXT UNIQUE, valid INTEGER, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS tokens (id INTEGER PRIMARY KEY, token TEXT UNIQUE, platform TEXT, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS spotify (id INTEGER PRIMARY KEY, email TEXT, password TEXT, valid INTEGER, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS netflix (id INTEGER PRIMARY KEY, email TEXT, password TEXT, valid INTEGER, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS roblox (id INTEGER PRIMARY KEY, username TEXT, password TEXT, valid INTEGER, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS cards (id INTEGER PRIMARY KEY, number TEXT, exp TEXT, cvv TEXT, country TEXT, valid INTEGER, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS stolen_data (id INTEGER PRIMARY KEY, data TEXT, source TEXT, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS history (id INTEGER PRIMARY KEY, action TEXT, details TEXT, date TEXT)");
        query.exec("CREATE TABLE IF NOT EXISTS licenses (key TEXT PRIMARY KEY, owner TEXT, date TEXT, used INTEGER DEFAULT 0)");
        query.exec("CREATE TABLE IF NOT EXISTS settings (key TEXT PRIMARY KEY, value TEXT)");
        return true;
    }

    bool saveToken(const QString& token, const QString& platform) {
        QString encrypted = CryptoManager::encrypt(token);
        QSqlQuery query;
        query.prepare("INSERT OR IGNORE INTO tokens (token, platform, date) VALUES (?, ?, ?)");
        query.addBindValue(encrypted);
        query.addBindValue(platform);
        query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        return query.exec();
    }

    QStringList getTokens() {
        QStringList tokens;
        QSqlQuery query("SELECT token FROM tokens");
        while (query.next()) {
            QString decrypted = CryptoManager::decrypt(query.value(0).toString());
            tokens.append(decrypted);
        }
        return tokens;
    }

    bool saveUsername(const QString& username, const QString& platform) {
        QSqlQuery query;
        query.prepare("INSERT OR IGNORE INTO usernames (username, platform, date) VALUES (?, ?, ?)");
        query.addBindValue(username);
        query.addBindValue(platform);
        query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        return query.exec();
    }

    bool saveCard(const QString& number, const QString& exp, const QString& cvv) {
        QSqlQuery query;
        query.prepare("INSERT OR IGNORE INTO cards (number, exp, cvv, country, valid, date) VALUES (?, ?, ?, ?, ?, ?)");
        query.addBindValue(number);
        query.addBindValue(exp);
        query.addBindValue(cvv);
        query.addBindValue("Generated");
        query.addBindValue(1);
        query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        return query.exec();
    }

    bool saveLicense(const QString& key, const QString& owner) {
        QSqlQuery query;
        query.prepare("INSERT OR IGNORE INTO licenses (key, owner, date, used) VALUES (?, ?, ?, ?)");
        query.addBindValue(key);
        query.addBindValue(owner);
        query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd"));
        query.addBindValue(0);
        return query.exec();
    }

    bool checkLicense(const QString& key) {
        QSqlQuery query;
        query.prepare("SELECT used FROM licenses WHERE key = ?");
        query.addBindValue(key);
        if (!query.exec() || !query.next()) {
            return false;
        }
        int used = query.value(0).toInt();
        if (used == 1) {
            return false;
        }
        query.prepare("UPDATE licenses SET used = 1 WHERE key = ?");
        query.addBindValue(key);
        query.exec();
        return true;
    }

    int getCount(const QString& table) {
        QSqlQuery query(QString("SELECT COUNT(*) FROM %1").arg(table));
        if (query.next()) {
            return query.value(0).toInt();
        }
        return 0;
    }

    QString getStats() {
        QString stats;
        QStringList tables = {"usernames", "nitro", "tokens", "spotify", "netflix", "roblox", "cards", "stolen_data", "licenses"};
        QStringList icons = {"👤", "🎁", "🔑", "🎵", "📺", "🎮", "💳", "💀", "🔑"};
        for (int i = 0; i < tables.size(); i++) {
            int count = getCount(tables[i]);
            stats += QString("%1 %2: %3\n").arg(icons[i], tables[i].toUpper(), QString::number(count));
        }
        return stats;
    }

    QString getSetting(const QString& key) {
        QSqlQuery query;
        query.prepare("SELECT value FROM settings WHERE key = ?");
        query.addBindValue(key);
        if (query.exec() && query.next()) {
            return query.value(0).toString();
        }
        return "";
    }

    void setSetting(const QString& key, const QString& value) {
        QSqlQuery query;
        query.prepare("INSERT OR REPLACE INTO settings (key, value) VALUES (?, ?)");
        query.addBindValue(key);
        query.addBindValue(value);
        query.exec();
    }

private:
    QSqlDatabase db;
};

// ============================================================
// SNIPE THREAD
// ============================================================

class SnipeThread : public QThread {
    Q_OBJECT
public:
    SnipeThread(const QString& token, const QString& password, int length, int threads, DatabaseManager* db, bool rareMode = false, bool createAccount = false)
        : m_token(token), m_password(password), m_length(length), m_threads(threads), m_db(db), m_stop(false), m_continuous(false), m_rareMode(rareMode), m_createAccount(createAccount) {}

    void stop() { m_stop = true; }
    void setContinuous(bool continuous) { m_continuous = continuous; }

signals:
    void progress(int current, int total, const QString& name, const QString& status);
    void finished(int found);
    void continuousUpdate(int totalFound);
    void accountCreated(const QString& username, const QString& token);

protected:
    void run() override {
        int totalFound = 0;
        do {
            int found = runSnipe();
            totalFound += found;
            if (m_continuous) {
                emit continuousUpdate(totalFound);
                for (int i = 0; i < 60 && !m_stop; i++) {
                    this->sleep(1);
                }
            }
        } while (m_continuous && !m_stop);
        emit finished(totalFound);
    }

private:
    int runSnipe() {
        int found = 0;
        vector<string> names;

        if (m_rareMode) {
            vector<string> rareWords = {
                "abc", "xyz", "dog", "cat", "fly", "sky", "big", "red", "fox", "ant",
                "love", "hate", "fire", "blue", "gold", "star", "moon", "rose", "tree", "fish",
                "apple", "heart", "stone", "green", "black", "white", "water", "earth", "light", "dream",
                "google", "apple", "microsoft", "amazon", "facebook", "twitter", "instagram", "tiktok",
                "fortnite", "valorant", "cod", "gta", "csgo", "minecraft", "roblox", "pubg",
                "admin", "root", "system", "network", "global", "server", "cloud", "data"
            };
            for (const string& word : rareWords) {
                names.push_back(word);
            }
        } else {
            string chars = "abcdefghijklmnopqrstuvwxyz";
            if (m_length == 3 || m_length == 4) chars += "0123456789";
            size_t charsLen = chars.length();
            
            if (m_length == 3) {
                for (size_t i = 0; i < charsLen && !m_stop; i++) {
                    for (size_t j = 0; j < charsLen && !m_stop; j++) {
                        for (size_t k = 0; k < charsLen && !m_stop; k++) {
                            string name = chars.substr(i, 1) + chars.substr(j, 1) + chars.substr(k, 1);
                            names.push_back(name);
                        }
                    }
                }
            } else if (m_length == 4) {
                for (size_t i = 0; i < charsLen && !m_stop; i++) {
                    for (size_t j = 0; j < charsLen && !m_stop; j++) {
                        for (size_t k = 0; k < charsLen && !m_stop; k++) {
                            for (size_t l = 0; l < charsLen && !m_stop; l++) {
                                string name = chars.substr(i, 1) + chars.substr(j, 1) + chars.substr(k, 1) + chars.substr(l, 1);
                                names.push_back(name);
                            }
                        }
                    }
                }
            }
        }

        int total = names.size();
        int checked = 0;
        int threadCount = min(m_threads, (int)names.size());
        vector<std::thread> workerThreads;
        mutex mtx;
        int index = 0;

        auto checkName = [&]() {
            CURL* curl = curl_easy_init();
            if (!curl) return;

            while (!m_stop) {
                string name;
                {
                    lock_guard<mutex> lock(mtx);
                    if (index >= (int)names.size()) break;
                    name = names[index++];
                }

                QString qName = QString::fromStdString(name);
                QString url = QString("https://discord.com/api/v9/users/@me/username?username=%1").arg(qName);
                QString auth = QString("Authorization: %1").arg(m_token);

                struct curl_slist* headers = nullptr;
                headers = curl_slist_append(headers, auth.toUtf8().constData());
                headers = curl_slist_append(headers, "Content-Type: application/json");

                curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
                curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
                curl_easy_setopt(curl, CURLOPT_TIMEOUT, 8L);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

                string response;
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

                CURLcode res = curl_easy_perform(curl);
                long http_code = 0;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

                QString status;
                if (res == CURLE_OK && http_code == 200) {
                    status = "available";
                    emit progress(checked++, total, qName, status);
                    if (m_createAccount) {
                        createAccount(qName);
                    }
                } else if (http_code == 400) {
                    status = "invalid";
                    emit progress(checked++, total, qName, status);
                } else if (http_code == 429) {
                    status = "ratelimit";
                    emit progress(checked++, total, qName, status);
                    this_thread::sleep_for(chrono::seconds(3));
                } else if (http_code == 403) {
                    status = "banned";
                    emit progress(checked++, total, qName, status);
                } else {
                    status = "taken";
                    emit progress(checked++, total, qName, status);
                }

                curl_slist_free_all(headers);
            }
            curl_easy_cleanup(curl);
        };

        for (int i = 0; i < threadCount; i++) {
            workerThreads.emplace_back(checkName);
        }

        for (auto& t : workerThreads) {
            if (t.joinable()) t.join();
        }

        return found;
    }

    void createAccount(const QString& username) {
        QString email = QString::fromStdString("user" + to_string(rand() % 1000000) + "@temp-mail.org");
        QString password = QString::fromStdString("Password" + to_string(rand() % 1000000));

        QJsonObject json;
        json["email"] = email;
        json["username"] = username;
        json["password"] = password;
        json["consent"] = true;

        QNetworkRequest request(QUrl("https://discord.com/api/v9/auth/register"));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

        QNetworkAccessManager manager;
        QNetworkReply* reply = manager.post(request, QJsonDocument(json).toJson());

        QEventLoop loop;
        connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        loop.exec();

        if (reply->error() == QNetworkReply::NoError) {
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            QString token = doc.object()["token"].toString();
            if (!token.isEmpty()) {
                emit accountCreated(username, token);
                m_db->saveToken(token, "created");
                m_db->saveUsername(username, "created");
            }
        }
    }

    static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
        ((string*)userp)->append((char*)contents, size * nmemb);
        return size * nmemb;
    }

    QString m_token, m_password;
    int m_length, m_threads;
    DatabaseManager* m_db;
    bool m_stop;
    bool m_continuous;
    bool m_rareMode;
    bool m_createAccount;
};

// ============================================================
// MAIN WINDOW - INTERFACE SIMPLE ET INTUITIVE
// ============================================================

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("🐯 ROOTSHOP v12.0 - ULTIMATE");
        resize(1300, 850);
        setMinimumSize(1100, 700);

        setStyleSheet(R"(
            QMainWindow {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 #0a0a1a, stop:0.5 #1a0a2e, stop:1 #0a0a1a);
            }
            QTabWidget::pane {
                background: rgba(10,10,26,0.3);
                border: 1px solid rgba(255,215,0,0.03);
                border-radius: 15px;
            }
            QTabBar::tab {
                background: rgba(26,26,58,0.2);
                color: rgba(0,255,204,0.3);
                padding: 14px 35px;
                margin-right: 3px;
                border-top-left-radius: 14px;
                border-top-right-radius: 14px;
                font-size: 14px;
                font-weight: 700;
                letter-spacing: 3px;
                text-transform: uppercase;
                border: 1px solid rgba(255,215,0,0.02);
            }
            QTabBar::tab:selected {
                background: rgba(255,215,0,0.03);
                color: #ffd700;
                border: 1px solid rgba(255,215,0,0.06);
            }
            QTabBar::tab:hover {
                background: rgba(42,42,90,0.15);
                color: #00ffcc;
            }
            QLabel {
                color: rgba(0,255,204,0.5);
                font-size: 13px;
                font-weight: 600;
                letter-spacing: 3px;
            }
            QLineEdit {
                background: rgba(26,26,42,0.3);
                color: #00ffcc;
                border: 1px solid rgba(42,42,74,0.15);
                border-radius: 12px;
                padding: 12px 20px;
                font-size: 13px;
                font-family: 'Courier New', monospace;
            }
            QLineEdit:focus {
                border: 1px solid rgba(255,215,0,0.15);
                background: rgba(26,26,42,0.5);
            }
            QPushButton {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255,215,0,0.05), stop:1 rgba(255,107,0,0.05));
                color: #ffd700;
                border: 1px solid rgba(255,215,0,0.04);
                border-radius: 14px;
                padding: 12px 28px;
                font-size: 14px;
                font-weight: 700;
                letter-spacing: 3px;
                text-transform: uppercase;
            }
            QPushButton:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255,215,0,0.12), stop:1 rgba(255,107,0,0.12));
                border: 1px solid rgba(255,215,0,0.1);
                color: #ffffff;
            }
            QPushButton:disabled {
                background: rgba(255,255,255,0.02);
                color: rgba(255,255,255,0.08);
                border: 1px solid rgba(255,255,255,0.02);
            }
            QTextEdit {
                background: rgba(10,10,26,0.3);
                color: #00ffcc;
                border: 1px solid rgba(42,42,74,0.1);
                border-radius: 14px;
                font-family: 'Courier New', monospace;
                font-size: 12px;
                padding: 15px;
            }
            QProgressBar {
                background: rgba(26,26,42,0.2);
                border: 1px solid rgba(42,42,74,0.1);
                border-radius: 12px;
                text-align: center;
                color: #ffd700;
                font-weight: 700;
                height: 30px;
            }
            QProgressBar::chunk {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                    stop:0 #ffd700, stop:0.5 #ff8c00, stop:1 #ff6b00);
                border-radius: 12px;
            }
            QListWidget {
                background: rgba(10,10,26,0.3);
                color: #00ffcc;
                border: 1px solid rgba(42,42,74,0.1);
                border-radius: 14px;
                font-family: 'Courier New', monospace;
                font-size: 12px;
                padding: 12px;
            }
            QListWidget::item:selected {
                background: rgba(255,215,0,0.03);
                color: #ffd700;
            }
            QComboBox {
                background: rgba(26,26,42,0.3);
                color: #00ffcc;
                border: 1px solid rgba(42,42,74,0.15);
                border-radius: 12px;
                padding: 10px 18px;
                font-size: 13px;
            }
            QStatusBar {
                background: rgba(10,10,26,0.3);
                color: rgba(255,255,255,0.03);
                border-top: 1px solid rgba(255,215,0,0.01);
            }
            QMenuBar {
                background: rgba(10,10,26,0.3);
                color: rgba(0,255,204,0.2);
                border-bottom: 1px solid rgba(255,215,0,0.01);
            }
            QMenuBar::item:selected {
                background: rgba(42,42,90,0.15);
                color: #ffd700;
            }
            QMenu {
                background: rgba(10,10,26,0.95);
                color: #00ffcc;
                border: 1px solid rgba(42,42,74,0.1);
                border-radius: 14px;
            }
            QMenu::item:selected {
                background: rgba(255,215,0,0.03);
                color: #ffd700;
            }
            QGroupBox {
                border: 1px solid rgba(255,215,0,0.02);
                border-radius: 16px;
                margin-top: 18px;
                padding-top: 14px;
                color: #ffd700;
                font-weight: 700;
                letter-spacing: 3px;
                text-transform: uppercase;
            }
            QGroupBox::title {
                subcontrol-origin: margin;
                left: 22px;
                padding: 0 16px;
                color: #ffd700;
            }
            QCheckBox {
                color: rgba(0,255,204,0.4);
                font-size: 13px;
                font-weight: 600;
                letter-spacing: 2px;
            }
            QCheckBox::indicator {
                width: 16px;
                height: 16px;
                border-radius: 4px;
                border: 1px solid rgba(255,215,0,0.1);
                background: rgba(26,26,42,0.2);
            }
            QCheckBox::indicator:checked {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255,215,0,0.3), stop:1 rgba(255,107,0,0.3));
                border: 1px solid rgba(255,215,0,0.15);
            }
        )");

        db = new DatabaseManager();

        // Vérification de la licence
        bool licenseValid = false;
        while (!licenseValid) {
            QString key = QInputDialog::getText(this, "🔑 Licence", "Entrez votre clé de licence:");
            if (key.isEmpty()) {
                QMessageBox::critical(this, "Erreur", "Licence requise pour utiliser le logiciel.");
                QApplication::quit();
                return;
            }
            if (db->checkLicense(key)) {
                licenseValid = true;
                QMessageBox::information(this, "Succès", "✅ Licence validée !");
            } else {
                QMessageBox::critical(this, "Erreur", "❌ Clé invalide ou déjà utilisée.");
            }
        }

        createMenu();

        tabs = new QTabWidget(this);
        tabs->setDocumentMode(true);
        tabs->setTabPosition(QTabWidget::North);
        setCentralWidget(tabs);

        createSnipeTab();
        createTokensTab();
        createLeaksTab();
        createDashboardTab();
        createDarkTab();
        createLogsTab();
        createSettingsTab();

        statusLabel = new QLabel("🐯 ROOTSHOP v12.0 - ULTIMATE - PRÊT");
        statusLabel->setStyleSheet("color: rgba(255,215,0,0.15); font-weight: 700; font-size: 14px; letter-spacing: 5px;");
        statusBar()->addWidget(statusLabel);

        addLog("🐯 ROOTSHOP v12.0 - ULTIMATE");
        addLog("📖 Interface simple et intuitive");
        addLog("🎯 Options: 3L | 4L | Mots rares | Création de comptes");
        addLog("🔑 Licence validée avec succès");
        addLog("💡 Ajoutez vos tokens dans l'onglet TOKENS");
    }

    ~MainWindow() { delete db; }

private slots:
    void startSnipe() {
        QString token = tokenInput->text().trimmed();
        QString password = passInput->text().trimmed();
        int length = lengthCombo->currentText().toInt();
        int threads = threadsCombo->currentText().toInt();
        bool rareMode = rareCheckbox->isChecked();
        bool createAccount = accountCheckbox->isChecked();

        if (token.isEmpty() || password.isEmpty()) {
            QMessageBox::critical(this, "Erreur", "Token et mot de passe requis.");
            return;
        }

        snipeBtn->setEnabled(false);
        resultArea->clear();
        progressBar->setValue(0);
        addLog(QString("🚀 Lancement du snipe (%1 threads)...").arg(threads));
        statusLabel->setText("🔥 SNIPING EN COURS...");

        SnipeThread* thread = new SnipeThread(token, password, length, threads, db, rareMode, createAccount);
        thread->setContinuous(continuousMode);
        connect(thread, &SnipeThread::progress, this, &MainWindow::onSnipeProgress);
        connect(thread, &SnipeThread::finished, this, &MainWindow::onSnipeFinished);
        connect(thread, &SnipeThread::continuousUpdate, this, &MainWindow::onContinuousUpdate);
        connect(thread, &SnipeThread::accountCreated, this, &MainWindow::onAccountCreated);
        connect(thread, &SnipeThread::destroyed, this, [this]() {
            snipeBtn->setEnabled(true);
            statusLabel->setText("✅ SNIPE TERMINÉ");
        });
        thread->start();
    }

    void onSnipeProgress(int current, int total, const QString& name, const QString& status) {
        progressBar->setValue((current * 100) / total);
        
        if (status == "available") {
            resultArea->setTextColor(QColor("#00ff88"));
            resultArea->append(QString("✅ [AVAILABLE] %1").arg(name));
            addLog(QString("✅ [AVAILABLE] %1").arg(name));
        } else if (status == "taken") {
            resultArea->setTextColor(QColor("#ff4444"));
            resultArea->append(QString("❌ [TAKEN] %1").arg(name));
        } else if (status == "invalid") {
            resultArea->setTextColor(QColor("#ffaa00"));
            resultArea->append(QString("⚠️ [INVALID] %1").arg(name));
        } else if (status == "banned") {
            resultArea->setTextColor(QColor("#ff00aa"));
            resultArea->append("🚫 [BANNED]");
        } else if (status == "ratelimit") {
            resultArea->setTextColor(QColor("#00ffcc"));
            resultArea->append(QString("⏳ [RATE-LIMIT] %1").arg(name));
        }
        resultArea->setTextColor(QColor("#00ffcc"));
        resultArea->ensureCursorVisible();
    }

    void onSnipeFinished(int found) {
        resultArea->setTextColor(QColor("#ffd700"));
        resultArea->append(QString("\n✅ SNIPE TERMINÉ - %1 TROUVÉS !").arg(found));
        addLog(QString("✅ Sniping terminé: %1 trouvés").arg(found));
        statusLabel->setText(QString("✅ TERMINÉ - %1 TROUVÉS").arg(found));
        progressBar->setValue(100);
        snipeBtn->setEnabled(true);
        resultArea->setTextColor(QColor("#00ffcc"));
    }

    void onContinuousUpdate(int totalFound) {
        statusLabel->setText(QString("🔄 CONTINU - %1 TROUVÉS").arg(totalFound));
    }

    void onAccountCreated(const QString& username, const QString&) {
        addLog(QString("✅ Compte créé: %1").arg(username));
        resultArea->setTextColor(QColor("#ffd700"));
        resultArea->append(QString("🎉 [COMPTE CRÉÉ] %1").arg(username));
        resultArea->setTextColor(QColor("#00ffcc"));
        refreshTokens();
    }

    void stopSnipe() {
        addLog("⏹ Arrêt...");
        statusLabel->setText("⏹ ARRÊT EN COURS...");
        snipeBtn->setEnabled(true);
    }

    void toggleContinuous() {
        continuousMode = !continuousMode;
        QString status = continuousMode ? "ACTIVÉ" : "DÉSACTIVÉ";
        addLog(QString("🔄 Mode continu %1").arg(status));
        continuousBtn->setText(continuousMode ? "⏸ CONTINU (ACTIF)" : "🔄 CONTINU");
        continuousBtn->setStyleSheet(continuousMode ? 
            "QPushButton { color: #00ff88; border: 1px solid rgba(0,255,136,0.15); }" :
            "QPushButton { color: #ffd700; border: 1px solid rgba(255,215,0,0.04); }");
    }

    void addToken() {
        QString token = tokenEntry->text().trimmed();
        if (token.isEmpty() || token.length() < 10) {
            QMessageBox::warning(this, "Erreur", "Token invalide.");
            return;
        }
        if (db->saveToken(token, "manual")) {
            addLog(QString("✅ Token ajouté: %1...").arg(token.left(20)));
            tokenEntry->clear();
            refreshTokens();
        }
    }

    void refreshTokens() {
        tokenList->clear();
        QStringList tokens = db->getTokens();
        for (int i = 0; i < tokens.size(); i++) {
            QString display = tokens[i].left(35) + "...";
            tokenList->addItem(QString("%1. %2").arg(i+1).arg(display));
        }
    }

    void refreshDashboard() {
        QString stats = db->getStats();
        dashboardArea->setText(stats);
    }

    void addLog(const QString& msg) {
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        logArea->append(QString("[%1] %2").arg(timestamp, msg));
    }

    void clearLogs() {
        logArea->clear();
    }

    void exportData() {
        QString filename = QFileDialog::getSaveFileName(this, "Exporter", "rootshop_export.txt", "Text Files (*.txt)");
        if (filename.isEmpty()) return;

        QFile file(filename);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << "🐯 ROOTSHOP v12.0 - EXPORT\n";
            out << QString(50, '=') << "\n\n";
            out << "Date: " << QDateTime::currentDateTime().toString() << "\n\n";
            QStringList tables = {"usernames", "nitro", "tokens", "spotify", "netflix", "roblox", "cards", "stolen_data", "licenses"};
            for (const QString& table : tables) {
                out << QString("--- %1 ---\n").arg(table.toUpper());
                out << "\n";
            }
            file.close();
            addLog(QString("💾 Export: %1").arg(filename));
            QMessageBox::information(this, "Export", "Export terminé !");
        }
    }

    void showHelp() {
        QMessageBox::information(this, "Aide",
            "🐯 ROOTSHOP v12.0 - ULTIMATE\n\n"
            "📖 GUIDE D'UTILISATION:\n\n"
            "1️⃣ AJOUTER DES TOKENS\n"
            "   - Allez dans l'onglet TOKENS\n"
            "   - Collez votre token Discord\n"
            "   - Cliquez sur AJOUTER\n\n"
            "2️⃣ LANCER UN SNIPE\n"
            "   - Allez dans l'onglet SNIPE\n"
            "   - Entrez un token et mot de passe\n"
            "   - Choisissez 3L ou 4L\n"
            "   - Cliquez sur LANCER\n\n"
            "3️⃣ OPTIONS\n"
            "   - Mots rares: scanne des mots courts\n"
            "   - Créer comptes: crée des comptes automatiquement\n"
            "   - Mode continu: tourne en boucle\n\n"
            "4️⃣ LICENCE\n"
            "   - Entrez votre clé au premier lancement\n"
            "   - La clé est vérifiée automatiquement\n\n"
            "🎨 COULEURS:\n"
            "✅ VERT = Disponible\n"
            "❌ ROUGE = Déjà pris\n"
            "⚠️ JAUNE = Invalide\n"
            "🚫 VIOLET = Bloqué");
    }

    void showAbout() {
        QMessageBox::about(this, "À propos",
            "🐯 ROOTSHOP v12.0 - ULTIMATE\n\n"
            "Auteur: bsuhb\n"
            "Licence: Commercial\n\n"
            "💎 Interface simple et intuitive\n"
            "🚀 Performance maximale\n"
            "🔑 Système de licence intégré\n"
            "🎯 Pour tous les utilisateurs");
    }

private:
    void createMenu() {
        QMenuBar* menuBar = this->menuBar();

        QMenu* fileMenu = menuBar->addMenu("📁 FICHIER");
        QAction* exportAction = fileMenu->addAction("💾 Exporter");
        connect(exportAction, &QAction::triggered, this, &MainWindow::exportData);
        fileMenu->addSeparator();
        QAction* quitAction = fileMenu->addAction("🚪 Quitter");
        connect(quitAction, &QAction::triggered, this, &QWidget::close);

        QMenu* helpMenu = menuBar->addMenu("❓ AIDE");
        QAction* helpAction = helpMenu->addAction("📖 Aide");
        connect(helpAction, &QAction::triggered, this, &MainWindow::showHelp);
        QAction* aboutAction = helpMenu->addAction("ℹ️ À propos");
        connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
    }

    void createSnipeTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("🎯 SNIPE");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);
        groupLayout->setSpacing(18);

        QGridLayout* grid = new QGridLayout();
        grid->setSpacing(18);

        QLabel* tokenLabel = new QLabel("Token:");
        grid->addWidget(tokenLabel, 0, 0);

        tokenInput = new QLineEdit();
        tokenInput->setMinimumWidth(550);
        tokenInput->setPlaceholderText("Collez votre token Discord ici");
        grid->addWidget(tokenInput, 0, 1);

        QLabel* passLabel = new QLabel("Mot de passe:");
        grid->addWidget(passLabel, 1, 0);

        passInput = new QLineEdit();
        passInput->setEchoMode(QLineEdit::Password);
        passInput->setPlaceholderText("Mot de passe du compte");
        grid->addWidget(passInput, 1, 1);

        QHBoxLayout* optionsLayout = new QHBoxLayout();
        optionsLayout->setSpacing(30);

        QLabel* lengthLabel = new QLabel("Longueur:");
        optionsLayout->addWidget(lengthLabel);

        lengthCombo = new QComboBox();
        lengthCombo->addItems({"3", "4"});
        lengthCombo->setToolTip("3L: 46 656 combos | 4L: 456 976 combos");
        optionsLayout->addWidget(lengthCombo);

        QLabel* threadsLabel = new QLabel("Threads:");
        optionsLayout->addWidget(threadsLabel);

        threadsCombo = new QComboBox();
        for (int i = 1; i <= 10; i++) {
            threadsCombo->addItem(QString::number(i));
        }
        threadsCombo->setCurrentText("5");
        threadsCombo->setToolTip("Plus de threads = plus rapide, mais plus de risque");
        optionsLayout->addWidget(threadsCombo);

        rareCheckbox = new QCheckBox("Mots rares");
        rareCheckbox->setToolTip("Scanne des mots courts comme 'abc', 'dog'");
        optionsLayout->addWidget(rareCheckbox);

        accountCheckbox = new QCheckBox("Créer comptes");
        accountCheckbox->setToolTip("Crée un compte Discord automatiquement");
        optionsLayout->addWidget(accountCheckbox);

        optionsLayout->addStretch();
        grid->addLayout(optionsLayout, 2, 0, 1, 2);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->setSpacing(18);

        snipeBtn = new QPushButton("🚀 LANCER");
        snipeBtn->setMinimumWidth(160);
        connect(snipeBtn, &QPushButton::clicked, this, &MainWindow::startSnipe);
        btnLayout->addWidget(snipeBtn);

        QPushButton* stopBtn = new QPushButton("⏹ ARRÊTER");
        stopBtn->setMinimumWidth(130);
        stopBtn->setStyleSheet("QPushButton { color: #ff4444; border: 1px solid rgba(255,68,68,0.1); }");
        connect(stopBtn, &QPushButton::clicked, this, &MainWindow::stopSnipe);
        btnLayout->addWidget(stopBtn);

        continuousBtn = new QPushButton("🔄 CONTINU");
        continuousBtn->setMinimumWidth(150);
        connect(continuousBtn, &QPushButton::clicked, this, &MainWindow::toggleContinuous);
        btnLayout->addWidget(continuousBtn);

        QPushButton* clearBtn = new QPushButton("🗑 EFFACER");
        connect(clearBtn, &QPushButton::clicked, this, [this]() { resultArea->clear(); });
        btnLayout->addWidget(clearBtn);

        btnLayout->addStretch();
        grid->addLayout(btnLayout, 3, 0, 1, 2);

        groupLayout->addLayout(grid);

        progressBar = new QProgressBar();
        progressBar->setRange(0, 100);
        progressBar->setValue(0);
        progressBar->setMinimumHeight(30);
        groupLayout->addWidget(progressBar);

        resultArea = new QTextEdit();
        resultArea->setReadOnly(true);
        resultArea->setMinimumHeight(220);
        resultArea->setMaximumHeight(400);
        groupLayout->addWidget(resultArea);

        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "🎯 SNIPE");
    }

    void createTokensTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("🔑 TOKENS");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        QLabel* infoLabel = new QLabel("Ajoutez vos tokens Discord ici. Ils seront chiffrés.");
        infoLabel->setStyleSheet("color: rgba(0,255,204,0.3); font-size: 12px; letter-spacing: 2px;");
        groupLayout->addWidget(infoLabel);

        QHBoxLayout* addLayout = new QHBoxLayout();
        QLabel* addLabel = new QLabel("Token:");
        addLayout->addWidget(addLabel);

        tokenEntry = new QLineEdit();
        tokenEntry->setMinimumWidth(550);
        tokenEntry->setPlaceholderText("Collez un token Discord");
        addLayout->addWidget(tokenEntry);

        QPushButton* addBtn = new QPushButton("➕ AJOUTER");
        connect(addBtn, &QPushButton::clicked, this, &MainWindow::addToken);
        addLayout->addWidget(addBtn);

        QPushButton* refreshBtn = new QPushButton("🔄 RAFRAÎCHIR");
        connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshTokens);
        addLayout->addWidget(refreshBtn);

        groupLayout->addLayout(addLayout);

        QLabel* listLabel = new QLabel("Vos tokens:");
        listLabel->setStyleSheet("color: rgba(0,255,204,0.3); margin-top: 10px;");
        groupLayout->addWidget(listLabel);

        tokenList = new QListWidget();
        tokenList->setMinimumHeight(300);
        groupLayout->addWidget(tokenList);

        refreshTokens();
        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "🔑 TOKENS");
    }

    void createLeaksTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("📦 LEAKS");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        QHBoxLayout* fileLayout = new QHBoxLayout();
        QLabel* fileLabel = new QLabel("Fichier:");
        fileLayout->addWidget(fileLabel);

        leakPath = new QLineEdit();
        leakPath->setMinimumWidth(450);
        leakPath->setPlaceholderText("Chemin du fichier de fuite");
        fileLayout->addWidget(leakPath);

        QPushButton* browseBtn = new QPushButton("📂 PARCOURIR");
        connect(browseBtn, &QPushButton::clicked, this, [this]() {
            QString path = QFileDialog::getOpenFileName(this, "Sélectionner un fichier");
            if (!path.isEmpty()) {
                leakPath->setText(path);
            }
        });
        fileLayout->addWidget(browseBtn);

        groupLayout->addLayout(fileLayout);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->setSpacing(12);

        QPushButton* spotifyBtn = new QPushButton("🎵 Spotify");
        btnLayout->addWidget(spotifyBtn);

        QPushButton* robloxBtn = new QPushButton("🎮 Roblox");
        btnLayout->addWidget(robloxBtn);

        QPushButton* netflixBtn = new QPushButton("📺 Netflix");
        btnLayout->addWidget(netflixBtn);

        QPushButton* cardsBtn = new QPushButton("💳 Générer cartes");
        cardsBtn->setStyleSheet("QPushButton { color: #ff6b00; }");
        connect(cardsBtn, &QPushButton::clicked, this, &MainWindow::generateCards);
        btnLayout->addWidget(cardsBtn);

        QPushButton* extractBtn = new QPushButton("📦 TOUT");
        btnLayout->addWidget(extractBtn);

        btnLayout->addStretch();
        groupLayout->addLayout(btnLayout);

        leakResults = new QTextEdit();
        leakResults->setReadOnly(true);
        leakResults->setMinimumHeight(220);
        groupLayout->addWidget(leakResults);

        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "📦 LEAKS");
    }

    void generateCards() {
        bool ok;
        int count = QInputDialog::getInt(this, "Générer des cartes", "Nombre de cartes:", 10, 1, 1000, 1, &ok);
        if (!ok) return;

        leakResults->clear();
        addLog(QString("💳 Génération de %1 cartes...").arg(count));

        for (int i = 0; i < count; i++) {
            QString number = generateCardNumber();
            QString exp = QString::number(rand() % 12 + 1).rightJustified(2, '0') + "/" + QString::number(rand() % 5 + 2025);
            QString cvv = QString::number(rand() % 1000).rightJustified(3, '0');
            
            db->saveCard(number, exp, cvv);
            leakResults->append(QString("💳 %1 | Exp: %2 | CVV: %3").arg(number, exp, cvv));
        }

        addLog(QString("✅ %1 cartes générées").arg(count));
        leakResults->append(QString("\n✅ %1 cartes générées et sauvegardées !").arg(count));
        QMessageBox::information(this, "Succès", QString("%1 cartes générées !").arg(count));
    }

    QString generateCardNumber() {
        QString number = "4";
        for (int i = 0; i < 14; i++) {
            number += QString::number(rand() % 10);
        }
        int sum = 0;
        for (int i = 0; i < number.length(); i++) {
            int digit = number[i].digitValue();
            if (i % 2 == 0) {
                digit *= 2;
                if (digit > 9) digit -= 9;
            }
            sum += digit;
        }
        int checksum = (10 - (sum % 10)) % 10;
        return number + QString::number(checksum);
    }

    void createDashboardTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("📊 DASHBOARD");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        dashboardArea = new QTextEdit();
        dashboardArea->setReadOnly(true);
        dashboardArea->setMinimumHeight(300);
        dashboardArea->setFont(QFont("Courier New", 14));
        groupLayout->addWidget(dashboardArea);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        QPushButton* refreshBtn = new QPushButton("🔄 RAFRAÎCHIR");
        connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshDashboard);
        btnLayout->addWidget(refreshBtn);

        QPushButton* exportDashBtn = new QPushButton("📊 EXPORTER");
        btnLayout->addWidget(exportDashBtn);

        btnLayout->addStretch();
        groupLayout->addLayout(btnLayout);

        refreshDashboard();
        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "📊 DASHBOARD");
    }

    void createDarkTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("🌐 DARK WEB");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->setSpacing(18);

        QPushButton* darkBtn = new QPushButton("🌐 DARK WEB");
        darkBtn->setStyleSheet("QPushButton { color: #ff00aa; }");
        connect(darkBtn, &QPushButton::clicked, this, [this]() {
            addLog("🌐 Lancement dark web...");
            QMessageBox::information(this, "Dark Web", "Assurez-vous que Tor est installé.");
        });
        btnLayout->addWidget(darkBtn);

        QPushButton* botnetBtn = new QPushButton("💀 BOTNET");
        botnetBtn->setStyleSheet("QPushButton { color: #ff4444; }");
        connect(botnetBtn, &QPushButton::clicked, this, [this]() {
            addLog("💀 Lancement botnet...");
            QMessageBox::warning(this, "Botnet", "⚠️ Utilisez à vos risques.");
        });
        btnLayout->addWidget(botnetBtn);

        QPushButton* vpnBtn = new QPushButton("🔄 VPN");
        connect(vpnBtn, &QPushButton::clicked, this, [this]() {
            addLog("🔄 VPN...");
            QMessageBox::information(this, "VPN", "Placez vpn_config.ovpn dans le dossier.");
        });
        btnLayout->addWidget(vpnBtn);

        btnLayout->addStretch();
        groupLayout->addLayout(btnLayout);

        darkResults = new QTextEdit();
        darkResults->setReadOnly(true);
        darkResults->setMinimumHeight(220);
        darkResults->setStyleSheet("color: #ff00aa;");
        groupLayout->addWidget(darkResults);

        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "🌐 DARK WEB");
    }

    void createLogsTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("📋 LOGS");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        logArea = new QTextEdit();
        logArea->setReadOnly(true);
        logArea->setMinimumHeight(300);
        logArea->setStyleSheet("color: #888888;");
        groupLayout->addWidget(logArea);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        QPushButton* clearBtn = new QPushButton("🗑 EFFACER");
        connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearLogs);
        btnLayout->addWidget(clearBtn);

        QPushButton* saveBtn = new QPushButton("💾 SAUVEGARDER");
        connect(saveBtn, &QPushButton::clicked, this, [this]() {
            QString path = QFileDialog::getSaveFileName(this, "Sauvegarder", "rootshop_logs.txt", "Text Files (*.txt)");
            if (!path.isEmpty()) {
                QFile file(path);
                if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                    QTextStream out(&file);
                    out << logArea->toPlainText();
                    file.close();
                    addLog(QString("💾 Logs sauvegardés: %1").arg(path));
                }
            }
        });
        btnLayout->addWidget(saveBtn);

        btnLayout->addStretch();
        groupLayout->addLayout(btnLayout);

        mainLayout->addWidget(groupBox);
        tabs->addTab(tab, "📋 LOGS");
    }

    void createSettingsTab() {
        QWidget* tab = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(tab);
        mainLayout->setSpacing(18);
        mainLayout->setContentsMargins(25, 25, 25, 25);

        QGroupBox* groupBox = new QGroupBox("⚙️ PARAMÈTRES");
        QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

        QLabel* webhookLabel = new QLabel("📢 Webhook Discord:");
        groupLayout->addWidget(webhookLabel);

        webhookInput = new QLineEdit();
        webhookInput->setPlaceholderText("https://discord.com/api/webhooks/...");
        webhookInput->setText(db->getSetting("webhook"));
        groupLayout->addWidget(webhookInput);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        QPushButton* testBtn = new QPushButton("🔔 Tester");
        connect(testBtn, &QPushButton::clicked, this, &MainWindow::testWebhook);
        btnLayout->addWidget(testBtn);

        QPushButton* saveBtn = new QPushButton("💾 Sauvegarder");
        connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveWebhook);
        btnLayout->addWidget(saveBtn);

        btnLayout->addStretch();
        groupLayout->addLayout(btnLayout);

        enableNotifications = new QCheckBox("✅ Activer les notifications Discord");
        enableNotifications->setChecked(db->getSetting("notifications") != "false");
        groupLayout->addWidget(enableNotifications);

        mainLayout->addWidget(groupBox);
        mainLayout->addStretch();
        tabs->addTab(tab, "⚙️ Paramètres");
    }

    void sendDiscordNotification(const QString& message) {
        if (!enableNotifications->isChecked()) return;
        
        QString url = db->getSetting("webhook");
        if (url.isEmpty()) return;
        
        QNetworkRequest request((QUrl(url)));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        
        QJsonObject json;
        json["content"] = message;
        
        QNetworkAccessManager* manager = new QNetworkAccessManager();
        manager->post(request, QJsonDocument(json).toJson());
    }

    void testWebhook() {
        QString url = webhookInput->text().trimmed();
        if (url.isEmpty()) {
            QMessageBox::warning(this, "Erreur", "URL du webhook vide.");
            return;
        }
        sendDiscordNotification("🔔 **Test du webhook réussi !**");
        QMessageBox::information(this, "Test", "Notification envoyée !");
    }

    void saveWebhook() {
        QString url = webhookInput->text().trimmed();
        db->setSetting("webhook", url);
        db->setSetting("notifications", enableNotifications->isChecked() ? "true" : "false");
        addLog("✅ Webhook sauvegardé");
        QMessageBox::information(this, "Succès", "Webhook sauvegardé !");
    }

    QTabWidget* tabs;
    QLineEdit* tokenInput;
    QLineEdit* passInput;
    QComboBox* lengthCombo;
    QComboBox* threadsCombo;
    QCheckBox* rareCheckbox;
    QCheckBox* accountCheckbox;
    QPushButton* snipeBtn;
    QPushButton* continuousBtn;
    QTextEdit* resultArea;
    QProgressBar* progressBar;
    QListWidget* tokenList;
    QLineEdit* tokenEntry;
    QLineEdit* leakPath;
    QTextEdit* leakResults;
    QTextEdit* dashboardArea;
    QTextEdit* darkResults;
    QTextEdit* logArea;
    QLabel* statusLabel;
    QLineEdit* webhookInput;
    QCheckBox* enableNotifications;
    DatabaseManager* db;
    bool continuousMode = false;
};

// ============================================================
// MAIN
// ============================================================

#include "rootshop.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));

    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(0, 0, 0));
    darkPalette.setColor(QPalette::WindowText, QColor(0, 255, 204));
    darkPalette.setColor(QPalette::Base, QColor(0, 0, 0));
    darkPalette.setColor(QPalette::AlternateBase, QColor(10, 10, 26));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(0, 255, 204));
    darkPalette.setColor(QPalette::ToolTipText, QColor(0, 0, 0));
    darkPalette.setColor(QPalette::Text, QColor(0, 255, 204));
    darkPalette.setColor(QPalette::Button, QColor(10, 10, 26));
    darkPalette.setColor(QPalette::ButtonText, QColor(0, 255, 204));
    darkPalette.setColor(QPalette::BrightText, QColor(255, 215, 0));
    app.setPalette(darkPalette);

    app.setApplicationName("ROOTSHOP ULTIMATE");
    app.setApplicationVersion("12.0.0");

    MainWindow window;
    window.show();
    return app.exec();
}
