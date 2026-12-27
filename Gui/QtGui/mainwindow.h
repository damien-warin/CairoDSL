#pragma once

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QCompleter>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QScrollArea>
#include <QByteArray>
#include <QDomDocument>
#include <QComboBox>
#include <QTableWidget>
#include <QStringList>
#include <QStringListModel>
#include <QToolButton>
#include <QAction>
#include "CairoDslHighlighter.h"
/*
 * CairoDSL
 * Copyright (C) 2026 Damien Warin
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License
 * version 3 only, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "CairoCompilerLib.h"
#include <Op.h>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void openFilename(QString filePath);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void openFile();
    void _openFilename(QString filePath);
    void saveSource();
    void saveSourceAs();
    void processCode();
    void saveOutput();
    void onMessageClicked(QListWidgetItem *item);
    void onTextChanged();
    void applyFilters();

    // Profils d'environnement
    void onEnvironmentProfileChanged(int index);
    void addEnvironmentProfile();
    void deleteEnvironmentProfile();
    void addEnvironmentVariable();
    void removeEnvironmentVariable();
    void refreshDynamicSymbols(QString *given_in = nullptr, bool static_rules = false);
    void refreshDynamicSymbolsConnect();

private:
    bool _writeSourceFile(const QString &filePath);
    void setupUi();
    void applyDarkStyle();
    void scanFileAndIncludes(const QString &, QSet<QString> &, QSet<QString> &, QSet<QString> &);


    void processXmlResponse(QList<struct MessageItem> &msg,
                            const QByteArray &out,
                            bool is_xml,
                            int ret);

    void displayOutputSvg(const QByteArray &svgData);
    void displayOutputPng(const QByteArray &pngData);
    void clearOutput();
    void clearMessages();
    void addMessage(const MessageItem &msg);
    void addLocalMessage(OpRunningState state, const QString &text);
    void selectEditorPosition(int firstLine,
                              int firstColumn,
                              int lastLine,
                              int lastColumn);

    void showOutputPlaceholder(const QString &text);
    void updateFilename();

    // Gestion des profils d'environnement
    void loadEnvironmentProfiles();
    void saveEnvironmentProfiles();
    void applyEnvironmentProfile();

    void loadEnvironmentProfile();

    //Gestion des filtres de messages
    void saveFilterSettings();
    void loadFilterSettings();

    // Completer
    void setupCompleter();
	void insertCompletion(const QString &completion);
	QString textUnderCursor() const;

    // Composants UI
    QPlainTextEdit *editor;
    CairoDslHighlighter *highlighter = nullptr;
    QCompleter *completer = nullptr;
    QStringListModel *completerModel = nullptr;
    QStringList static_completetions;

    QLabel *filenameLabel;
    QPushButton *openBtn;
    QPushButton *saveBtn;
    QPushButton *saveasBtn;
    QPushButton *sendBtn;

    QLabel *outputDisplay;
    QScrollArea *outputScrollArea;
    QPushButton *saveOutputBtn;

    QListWidget *messagesList;
    QToolButton *filterButton;
    QAction *actErrors;
    QAction *actMessages;
    QAction *actStates;

    // Interface des variables d'environnement
    QComboBox *environmentProfileCombo;
    QTableWidget *environmentTable;
    QPushButton *addEnvironmentProfileBtn;
    QPushButton *deleteEnvironmentProfileBtn;
    QPushButton *addEnvironmentVariableBtn;
    QPushButton *removeEnvironmentVariableBtn;

    // État courant
    QString currentFilePath;
    QByteArray currentOutputData;
    QString currentOutputType; // "svg" ou "png"
    int width;
    int height;
    QString currentEnvironmentProfile;
    QStringList managedEnvironmentVariables;
};
