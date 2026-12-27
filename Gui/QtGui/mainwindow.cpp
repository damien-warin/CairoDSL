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

#include <librsvg/rsvg.h>
#include <cairo.h>
#include "mainwindow.h"
#include "CairoCompilerLib.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QSet>
#include <QTextStream>
#include <QMessageBox>
#include <QSvgRenderer>
#include <QPixmap>
#include <QPainter>
#include <QKeyEvent>
#include <QTextCursor>
#include <QTextBlock>

#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>

#include <QMenu>

#include <QSettings>
#include <QInputDialog>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QTableWidgetItem>
#include <QRegularExpression>
#include <QScrollBar>

#include <QTranslator>
#include <QLocale>

#include <QLineEdit>
#include "CairoDslKeywords.h" // Fichier généré automatiquement par CMake



#include <QImage>

extern "C"{

QImage renderSVGWithLibrsvg(const QByteArray &svgData, int width, int height) {
    GError *error = nullptr;
    // 1. Charger le flux SVG en mémoire
    RsvgHandle *handle = rsvg_handle_new_from_data(
        reinterpret_cast<const guint8*>(svgData.constData()),
        svgData.size(),
        &error
    );

    if (!handle) {
        // Gérer l'erreur si besoin
        return QImage();
    }

    // 2. Créer la surface Cairo destination
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width, height);
    cairo_t *cr = cairo_create(surface);

    // 3. Rendu du SVG via librsvg (gestion complète des clipPath)
    RsvgRectangle viewport = { 0.0, 0.0, static_cast<double>(width), static_cast<double>(height) };
    rsvg_handle_render_document(handle, cr, &viewport, &error);

    cairo_surface_flush(surface);

    // 4. Conversion vers QImage (copie propre pour détruire la surface Cairo)
    QImage result(
        cairo_image_surface_get_data(surface),
        width,
        height,
        cairo_image_surface_get_stride(surface),
        QImage::Format_ARGB32_Premultiplied
    );
    QImage finalImage = result.copy(); // Copie indépendante du buffer C

    // Nettoyage
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    g_object_unref(handle);

    return finalImage;
}
}

void MainWindow::scanFileAndIncludes(const QString &filePath, QSet<QString> &modules, QSet<QString> &variables, QSet<QString> &visitedFiles) {
    // Éviter les boucles infinies si un fichier s'inclut mutuellement
    if (visitedFiles.contains(filePath)) return;
    visitedFiles.insert(filePath);

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QTextStream in(&file);
    QFileInfo fileInfo(filePath);
    QDir currentDir = fileInfo.dir();

    QRegularExpression includeRegex("#\\s*include\\s+\"([^\"]+)\"", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression modRegex("\\bmodule\\s+([A-Za-z_][A-Za-z0-9_]*)", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression varRegex("\\b([A-Za-z_][A-Za-z0-9_]*)\\s*=", QRegularExpression::CaseInsensitiveOption);

    while (!in.atEnd()) {
        QString line = in.readLine();

        // 1. Gérer les includes récursifs
        auto incMatch = includeRegex.match(line);
        if (incMatch.hasMatch()) {
            QString includedFilename = incMatch.captured(1);
            QString resolvedPath = currentDir.filePath(includedFilename);
            scanFileAndIncludes(resolvedPath, modules, variables, visitedFiles);
        }
    }
    file.seek(0);
    QByteArray data = file.readAll();

	QString content = QString::fromUtf8(data);
    refreshDynamicSymbols(&content, true);
    file.close();
}


void MainWindow::refreshDynamicSymbolsConnect() {
	refreshDynamicSymbols();
}

void MainWindow::refreshDynamicSymbols(QString *given_in, bool static_rules) {
    // Expressions régulières pour extraire les symboles du texte en cours d'édition
    QRegularExpression modRegex("\\bmodule\\s+([A-Za-z_][A-Za-z0-9_]*)", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression funcRegex("\\bfunction\\s+([A-Za-z_][A-Za-z0-9_]*)", QRegularExpression::CaseInsensitiveOption);
    QRegularExpression varRegex("\\b([A-Za-z_][A-Za-z0-9_]*)\\s*=", QRegularExpression::CaseInsensitiveOption);
    QSet<QString> modules;
    QSet<QString> functions;
    QSet<QString> variables;
    QString *in;
    if(given_in == nullptr)
    {
		in = new QString(editor->toPlainText());
    }
    else
    {
    	in = given_in;
        qDebug() << "MainWindow" << " Parse include ";
    }
    QStringList lines = in->split(QRegularExpression(R"(\r\n|\n|\r)"));

    for (const QString &line : lines) {
        qDebug() << "MainWindow" << " Parse Line " << line;

        // (Optionnel) Vous pouvez aussi garder la logique de gestion des #include ici
        // si un include est ajouté ou modifié au clavier !

        QRegularExpressionMatchIterator itmod = modRegex.globalMatch(line);
        while (itmod.hasNext()) {
            QRegularExpressionMatch match = itmod.next();
            modules.insert(match.captured(1));
        }

        QRegularExpressionMatchIterator itfunc = funcRegex.globalMatch(line);
        while (itfunc.hasNext()) {
            QRegularExpressionMatch match = itfunc.next();
            functions.insert(match.captured(1));
        }

        QRegularExpressionMatchIterator itvar = varRegex.globalMatch(line);
        while (itvar.hasNext()) {
            QRegularExpressionMatch match = itvar.next();
            variables.insert(match.captured(1));
        }

        // 1. Regex pour valider un nom de paramètre individuel
        QRegularExpression paramValidator(R"(^[A-Za-z_][A-Za-z0-9_]*$)");

        // 2. Regex globale pour capturer le module ou la fonction et son bloc d'arguments
        QRegularExpression rx(R"(\b(module|function)\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(([^)]*)\))");
        QRegularExpressionMatchIterator itvarmod = rx.globalMatch(line);

        while (itvarmod.hasNext()) {
            QRegularExpressionMatch match = itvarmod.next();
            QString argsBlock = match.captured(3);//Take 3e () inside regex

            // On découpe par rapport à la virgule
            QStringList params = argsBlock.split(',', Qt::SkipEmptyParts);
            for (const QString &param : params) {
                QString cleanParam = param.trimmed();

                // 3. On vérifie si le paramètre correspond bien à la syntaxe attendue
                if (paramValidator.match(cleanParam).hasMatch()) {
                    variables.insert(cleanParam);
                    qDebug() << "MainWindow" << "Paramètre valide accepté :" << cleanParam;
                } else if (!cleanParam.isEmpty()) {
                    qDebug() << "MainWindow" << "Attention: Paramètre invalide ignoré :" << cleanParam;
                }
            }
        }
    }
    if(in != given_in)
    	delete in;

    // Transmettre les nouveaux symboles à l'highlighter (qui appellera rehighlight())
    if (highlighter) {
    	if(static_rules)
    		highlighter->setIncludesRules(modules+functions, variables);
    	else
    		highlighter->setDynamicSymbols(modules+functions, variables);
    }

    if (completer) {
            QStringList allCompletions;
            // 1. Ajouter et nettoyer les mots-clés statiques (retirer les \b)
            for (const QString &rawKw : getCairoSmartCompletions()) {
                QString cleanKw = rawKw;
                if (!cleanKw.isEmpty()) {
                    allCompletions << cleanKw;
                }
            }

			for (const QString &rawKw : getCairoSystemSymbols()) {
				QString cleanKw = "$"+rawKw;
				if (!cleanKw.isEmpty()) {
					allCompletions << cleanKw;
				}
			}

            // 2. Ajouter les modules détectés
            for (const QString &mod : modules) {
                QString cleanMod = mod.trimmed();
                if (!cleanMod.isEmpty()) {
                    allCompletions << cleanMod;
                }
            }

            // 2.5 Ajouter les functions détectés
            for (const QString &func : functions) {
                QString cleanMod = func.trimmed();
                if (!cleanMod.isEmpty()) {
                    allCompletions << cleanMod;
                }
            }

            // 3. Ajouter les variables détectées
            for (const QString &var : variables) {
                QString cleanVar = var.trimmed();
                if (!cleanVar.isEmpty()) {
                    allCompletions << cleanVar;
                }
            }

            if(static_rules == false)
            	allCompletions << static_completetions;


            // 4. Nettoyer les doublons et trier par ordre alphabétique pour un meilleur rendu
            allCompletions.removeDuplicates();
            allCompletions.sort(Qt::CaseInsensitive);



            if(static_rules == true)
            {
            	static_completetions << allCompletions;
            	static_completetions.removeDuplicates();
            	static_completetions.sort(Qt::CaseInsensitive);
            }

            // 5. Injection dans le completer
            completer->setModel(new QStringListModel(allCompletions, completer));
            completer->popup()->installEventFilter(this);
        }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    applyDarkStyle();
    loadEnvironmentProfiles();
    loadFilterSettings();
    clearOutput();
}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, this);

    // =========================================================
    // PANNEAU GAUCHE : ÉDITEUR
    // =========================================================
    QWidget *editorPanel = new QWidget(this);
    QVBoxLayout *editorLayout = new QVBoxLayout(editorPanel);
    editorLayout->setContentsMargins(0, 0, 0, 0);
    editorLayout->setSpacing(0);

    // Header Éditeur
    QWidget *editorHeader = new QWidget(this);
    editorHeader->setObjectName("editorHeader");
    editorHeader->setFixedHeight(45);
    QHBoxLayout *editorHeaderLayout = new QHBoxLayout(editorHeader);

    QLabel *titleLabel = new QLabel("Cairo DSL", this);
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px; margin-right: 10px;");

    filenameLabel = new QLabel(tr("No file"), this);
    filenameLabel->setStyleSheet("color: #aaa; font-family: monospace; font-size: 12px;");

    openBtn = new QPushButton(tr("Open"), this);
    saveBtn = new QPushButton(tr("Save"), this);
    saveasBtn = new QPushButton(tr("Save As"), this);
    sendBtn = new QPushButton(tr("Send"), this);
    sendBtn->setObjectName("sendButton");
    sendBtn->setEnabled(false);

    editorHeaderLayout->addWidget(titleLabel);
    editorHeaderLayout->addWidget(filenameLabel, 1);
    editorHeaderLayout->addWidget(openBtn);
    editorHeaderLayout->addWidget(saveBtn);
    editorHeaderLayout->addWidget(saveasBtn);
    editorHeaderLayout->addWidget(sendBtn);

    // Zone d'édition et panneau d'environnement
    editor = new QPlainTextEdit(this);
    editor->setPlaceholderText(tr("Type your code here..."));
    editor->setTabStopDistance(4 * fontMetrics().horizontalAdvance(' '));

    editor->installEventFilter(this);

    highlighter = new CairoDslHighlighter(editor->document());

    QSplitter *editorSplitter = new QSplitter(Qt::Vertical, editorPanel);

    // Partie code
    QWidget *codePanel = new QWidget(editorSplitter);
    QVBoxLayout *codeLayout = new QVBoxLayout(codePanel);
    codeLayout->setContentsMargins(0, 0, 0, 0);
    codeLayout->addWidget(editor);

    // Partie environnement
    QWidget *environmentPanel = new QWidget(editorSplitter);
    QVBoxLayout *environmentLayout = new QVBoxLayout(environmentPanel);
    environmentLayout->setContentsMargins(8, 8, 8, 8);

    // Sélection et gestion des profils
    QHBoxLayout *profileLayout = new QHBoxLayout();

    QLabel *environmentTitle = new QLabel(tr("Environnement"), environmentPanel);

    environmentProfileCombo = new QComboBox(environmentPanel);
    environmentProfileCombo->setMinimumWidth(140);

    addEnvironmentProfileBtn =
        new QPushButton(tr("New profil"), environmentPanel);
    deleteEnvironmentProfileBtn =
        new QPushButton(tr("Delete profil"), environmentPanel);

    profileLayout->addWidget(environmentTitle);
    profileLayout->addWidget(environmentProfileCombo, 1);
    profileLayout->addWidget(addEnvironmentProfileBtn);
    profileLayout->addWidget(deleteEnvironmentProfileBtn);

    // Tableau des variables
    environmentTable = new QTableWidget(0, 2, environmentPanel);
    environmentTable->setHorizontalHeaderLabels({tr("Name"), tr("Value")});
    environmentTable->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents);
    environmentTable->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch);
    environmentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    environmentTable->setSelectionMode(QAbstractItemView::SingleSelection);
    environmentTable->setAlternatingRowColors(true);

    // Ajout et suppression des variables
    QHBoxLayout *variableLayout = new QHBoxLayout();

    addEnvironmentVariableBtn =
        new QPushButton(tr("Add variable"), environmentPanel);
    removeEnvironmentVariableBtn =
        new QPushButton(tr("Delete variable"), environmentPanel);

    variableLayout->addWidget(addEnvironmentVariableBtn);
    variableLayout->addWidget(removeEnvironmentVariableBtn);
    variableLayout->addStretch();

    environmentLayout->addLayout(profileLayout);
    environmentLayout->addWidget(environmentTable, 1);
    environmentLayout->addLayout(variableLayout);

    // Assemblage du séparateur vertical
    editorSplitter->addWidget(codePanel);
    editorSplitter->addWidget(environmentPanel);
    editorSplitter->setStretchFactor(0, 4);
    editorSplitter->setStretchFactor(1, 1);
    editorSplitter->setSizes({500, 180});

    editorLayout->addWidget(editorHeader);
    editorLayout->addWidget(editorSplitter);

    // =========================================================
    // PANNEAU DROIT
    // =========================================================
    QWidget *rightPanel = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);

    QSplitter *rightSplitter = new QSplitter(Qt::Vertical, this);

    // Panel Résultat
    QWidget *outputPanel = new QWidget(this);
    QVBoxLayout *outputLayout = new QVBoxLayout(outputPanel);
    outputLayout->setContentsMargins(0, 0, 0, 0);
    outputLayout->setSpacing(0);

    QWidget *outputHeader = new QWidget(this);
    outputHeader->setObjectName("panelHeader");
    outputHeader->setFixedHeight(40);
    QHBoxLayout *outputHeaderLayout = new QHBoxLayout(outputHeader);

    QLabel *outputTitle = new QLabel(tr("Result"), this);
    outputTitle->setStyleSheet("font-weight: bold;");
    saveOutputBtn = new QPushButton(tr("Save"), this);
    saveOutputBtn->setEnabled(false);

    outputHeaderLayout->addWidget(outputTitle, 1);
    outputHeaderLayout->addWidget(saveOutputBtn);

    outputDisplay = new QLabel(this);
    outputDisplay->setAlignment(Qt::AlignCenter);
    outputDisplay->setStyleSheet("background-color: #ffffff; color: #777777;");

    outputScrollArea = new QScrollArea(this);
    outputScrollArea->setWidget(outputDisplay);
    outputScrollArea->setWidgetResizable(true);

    outputLayout->addWidget(outputHeader);
    outputLayout->addWidget(outputScrollArea);

    // Panel Messages
    QWidget *messagesPanel = new QWidget(this);
    QVBoxLayout *messagesLayout = new QVBoxLayout(messagesPanel);
    messagesLayout->setContentsMargins(0, 0, 0, 0);
    messagesLayout->setSpacing(0);

    QWidget *messagesHeader = new QWidget(this);
    messagesHeader->setObjectName("panelHeader");
    messagesHeader->setFixedHeight(40);
    QHBoxLayout *messagesHeaderLayout = new QHBoxLayout(messagesHeader);
    QLabel *messagesTitle = new QLabel(tr("Messages"), this);
    messagesTitle->setStyleSheet("font-weight: bold;");
    messagesHeaderLayout->addWidget(messagesTitle);

    // Création du bouton de filtre déroulant
	filterButton = new QToolButton(this);
	filterButton->setText(tr("Filtres"));
	filterButton->setPopupMode(QToolButton::InstantPopup);

	QMenu *filterMenu = new QMenu(this);

	// Exemple d'actions cochables pour les principaux filtres
	// (Vous pouvez créer une action par état ou par grande catégorie)
	actErrors = filterMenu->addAction(tr("Erreurs (Error, ParseError)"));
	actErrors->setCheckable(true);
	actErrors->setChecked(true);

	actMessages = filterMenu->addAction(tr("General messages"));
	actMessages->setCheckable(true);
	actMessages->setChecked(true);

	actStates = filterMenu->addAction(tr("Execution states (Init, Run, etc.)"));
	actStates->setCheckable(true);
	actStates->setChecked(false); // Souvent masqué par défaut pour éviter le bruit visuel

	filterButton->setMenu(filterMenu);

	messagesHeaderLayout->addWidget(messagesTitle);
	messagesHeaderLayout->addStretch(); // Pousse le bouton à droite
	messagesHeaderLayout->addWidget(filterButton);

    messagesList = new QListWidget(this);

    messagesLayout->addWidget(messagesHeader);
    messagesLayout->addWidget(messagesList);
    messagesList->setAutoScroll(false);

    rightSplitter->addWidget(outputPanel);
    rightSplitter->addWidget(messagesPanel);
    rightSplitter->setStretchFactor(0, 65);
    rightSplitter->setStretchFactor(1, 35);

    rightLayout->addWidget(rightSplitter);

    mainSplitter->addWidget(editorPanel);
    mainSplitter->addWidget(rightPanel);
    mainLayout->addWidget(mainSplitter);

    // Signal / Slots Connects
    connect(openBtn, &QPushButton::clicked, this, &MainWindow::openFile);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveSource);
    connect(saveasBtn, &QPushButton::clicked, this, &MainWindow::saveSourceAs);
    connect(sendBtn, &QPushButton::clicked, this, &MainWindow::processCode);
    connect(saveOutputBtn, &QPushButton::clicked, this, &MainWindow::saveOutput);
    connect(messagesList, &QListWidget::itemClicked, this, &MainWindow::onMessageClicked);
    connect(editor, &QPlainTextEdit::textChanged, this, &MainWindow::onTextChanged);
    connect(actErrors, &QAction::toggled, this, &MainWindow::applyFilters);
    connect(actStates, &QAction::toggled, this, &MainWindow::applyFilters);
    connect(actMessages, &QAction::toggled, this, &MainWindow::applyFilters);

    connect(environmentProfileCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onEnvironmentProfileChanged);

    connect(addEnvironmentProfileBtn, &QPushButton::clicked,
            this, &MainWindow::addEnvironmentProfile);

    connect(deleteEnvironmentProfileBtn, &QPushButton::clicked,
            this, &MainWindow::deleteEnvironmentProfile);

    connect(addEnvironmentVariableBtn, &QPushButton::clicked,
            this, &MainWindow::addEnvironmentVariable);

    connect(removeEnvironmentVariableBtn, &QPushButton::clicked,
            this, &MainWindow::removeEnvironmentVariable);

    connect(environmentTable, &QTableWidget::itemChanged,
            this, [this](QTableWidgetItem *) {
                saveEnvironmentProfiles();
            });
    connect(editor->document(), &QTextDocument::contentsChanged,
                this, &MainWindow::refreshDynamicSymbolsConnect);

    setupCompleter();
    resize(1100, 700);
}

void MainWindow::applyFilters() {
    bool showErrors = actErrors->isChecked();
    bool showMessages = actMessages->isChecked();
    bool showStates = actStates->isChecked();

    for (int i = 0; i < messagesList->count(); ++i) {
        QListWidgetItem *item = messagesList->item(i);
        OpRunningState state = static_cast<OpRunningState>(item->data(Qt::UserRole + 6).toInt());

        bool visible = true;
        if (state == Error || state == ParseError) visible = showErrors;
        else if (state == Message) visible = showMessages;
        else visible = showStates; // Init, Run, Finished, etc.

        item->setHidden(!visible);
    }
    saveFilterSettings();
}

void MainWindow::saveFilterSettings() {
    QSettings settings("CairoDSL", "CairoDSL");

    // On sort de la hiérarchie des profils pour stocker ça proprement au niveau racine
    settings.beginGroup("MessageFilters");
    settings.setValue("showErrors", actErrors->isChecked());
    settings.setValue("showMessages", actMessages->isChecked());
    settings.setValue("showStates", actStates->isChecked());
    settings.endGroup();
}

void MainWindow::loadFilterSettings() {
	QSettings settings("CairoDSL", "CairoDSL");
	settings.beginGroup("MessageFilters");
	bool defaultErrors = settings.value("showErrors", true).toBool();
	bool defaultMessages = settings.value("showMessages", true).toBool();
	bool defaultStates = settings.value("showStates", false).toBool();
	if(defaultErrors)
		actErrors->setChecked(true);
	else
		actErrors->setChecked(false);
	if(defaultMessages)
		actMessages->setChecked(true);
	else
		actMessages->setChecked(false);
	if(defaultStates)
		actStates->setChecked(true);
	else
		actStates->setChecked(false);
	settings.endGroup();
	applyFilters();
}

void MainWindow::setupCompleter() {
    QStringList initialCompletions;
    initialCompletions << getCairoDslKeywords(); // mots-clés statiques

    completerModel = new QStringListModel(initialCompletions, this);

    completer = new QCompleter(completerModel, this); // On passe directement le modèle ici
    completer->setWidget(editor);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchStartsWith);
    completer->installEventFilter(this);
    completer->popup()->installEventFilter(this);

    connect(completer, QOverload<const QString &>::of(&QCompleter::activated),
            this, &MainWindow::insertCompletion);
}

void MainWindow::applyDarkStyle() {
    QString style = R"(
        QMainWindow { background-color: #040b28; color: #f1f5f9; }
        QWidget { color: #f1f5f9; font-family: sans-serif; }
        
        #editorHeader, #panelHeader {
            background-color: #091647;
            border-bottom: 1px solid #1b327a;
            padding: 0 5px;
        }

        QPlainTextEdit {
            background-color: #ffffff;
            color: #000000;
            font-family: monospace;
            font-size: 14px;
            border: none;
        }

		QMenu {
			background-color: #07123a;
			color: #f8fafc;
			border: 1px solid #1b327a;
		}
		
		QMenu::item {
			background-color: #07123a;
			color: #f8fafc;
			padding: 5px 20px;
		}
		
		QMenu::item:selected {
			background-color: #162e78;
			color: #fde047;
		}

        QPushButton {
            background-color: #122666;
            color: #f8fafc;
            border: 1px solid #24439c;
            border-radius: 4px;
            padding: 5px 12px;
            margin-left: 4px;
        }

        QToolButton {
            background-color: #122666;
            color: #f8fafc;
            border: 1px solid #24439c;
            border-radius: 4px;
            padding: 5px 12px;
            margin-left: 4px;
        }

		QPushButton:pressed {
			background-color: #0b1844;
			border-color: #f59e0b;
			padding-top: 6px;
			padding-bottom: 4px;
		}

        QPushButton:hover, QToolButton:hover {
            background-color: #1b3587;
            border-color: #f59e0b;
        }

        QPushButton:disabled, QToolButton:disabled {
            background-color: #081233;
            border-color: #13245c;
            color: #64748b;
        }

        #sendButton {
            background-color: #d97706;
            color: #090d1f;
            border: 1px solid #fbbf24;
            font-weight: bold;
        }

        #sendButton:hover {
            background-color: #f59e0b;
            color: #050814;
        }

        QListWidget {
            background-color: #03081f;
            border: none;
            font-family: monospace;
            font-size: 13px;
        }

        QListWidget::item {
            padding: 6px;
            margin-bottom: 2px;
            border-radius: 3px;
        }

        QListWidget::item:selected {
            background-color: #172f7a;
            color: #fde047;
        }

        QListWidget::item:hover {
            background-color: #0d1f5c;
        }

        QSplitter::handle { background-color: #1b327a; }
    )";
    this->setStyleSheet(style);


    // Panneau des variables d'environnement

    environmentTable->setStyleSheet(
        "QTableWidget {"
        "  background-color: #252526;"
        "  alternate-background-color: #2d2d30;"
        "  color: #eeeeee;"
        "  gridline-color: #444444;"
        "  selection-background-color: #264f78;"
        "  selection-color: #ffffff;"
        "}"
        "QTableWidget::item {"
        "  background-color: #252526;"
        "  color: #eeeeee;"
        "}"
        "QTableWidget::item:alternate {"
        "  background-color: #2d2d30;"
        "}"
        "QTableWidget QLineEdit {"
        "  background-color: #333333;"
        "  color: #eeeeee;"
        "  selection-background-color: #264f78;"
        "  selection-color: #ffffff;"
        "  border: 1px solid #555555;"
        "}"
        "QHeaderView::section {"
        "  background-color: #333333;"
        "  color: #eeeeee;"
        "  padding: 5px;"
        "  border: 1px solid #444444;"
        "}"
    );


    environmentProfileCombo->setStyleSheet(
        "QComboBox {"
        "  background-color: #333333;"
        "  color: #eeeeee;"
        "  border: 1px solid #555555;"
        "  padding: 4px;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #252526;"
        "  color: #eeeeee;"
        "  selection-background-color: #264f78;"
        "  selection-color: #ffffff;"
        "}"
    );

}



// Raccourcis clavier (Ctrl+O, Ctrl+S, Ctrl+Enter)
void MainWindow::onTextChanged() {
    if(editor->toPlainText().isEmpty() == false)
    	sendBtn->setEnabled(true);
    else
    	sendBtn->setEnabled(false);
}
/*
void MainWindow::insertCompletion(const QString &completion) {
    if (completer->widget() != editor)
        return;

    QTextCursor tc = editor->textCursor();
    int extra = completion.length() - completer->completionPrefix().length();
    tc.movePosition(QTextCursor::EndOfWord);
    tc.insertText(completion.right(extra));
    editor->setTextCursor(tc);
}*/

QString prefixUnderCursor(QTextDocument *doc, int pos) {
    int start = pos;
    while (start > 0) {
        QChar ch = doc->characterAt(start - 1);
        if (ch.isLetterOrNumber() || ch == QLatin1Char('_') || ch == QLatin1Char('$')) {
            --start;
        } else {
            break;
        }
    }
    QTextCursor tc(doc);
    tc.setPosition(start);
    tc.setPosition(pos, QTextCursor::KeepAnchor);
    return tc.selectedText();
}

QTextCursor getCompletionCursor(QPlainTextEdit *textEdit) {
    QTextCursor cursor = textEdit->textCursor();
    QTextDocument *doc = textEdit->document();
    int pos = cursor.position();
    int docLength = doc->characterCount() - 1;

    auto isWordChar = [](QChar c) {
        return c.isLetterOrNumber() || c == QLatin1Char('_');
    };

    int start = pos;
    while (start > 0 && isWordChar(doc->characterAt(start - 1))) {
        start--;
    }

    // Inclut le '$' uniquement s'il précède le mot (ex: $var|)
    if (start > 0 && doc->characterAt(start - 1) == QLatin1Char('$')) {
        start--;
    }

    int end = pos;
    // Gère le cas où le curseur est placé juste devant le '$' (ex: |$var)
    if (end < docLength && doc->characterAt(end) == QLatin1Char('$')) {
        end++;
    }
    while (end < docLength && isWordChar(doc->characterAt(end))) {
        end++;
    }

    cursor.setPosition(start);
    cursor.setPosition(end, QTextCursor::KeepAnchor);
    return cursor;
}

void MainWindow::insertCompletion(const QString &/*completionIgnored*/) {
    // 1. Récupérer la vue (la popup) du completer
    QAbstractItemView *popup = completer->popup();

    // 2. Trouver l'index exact de la ligne sélectionnée dans la popup
    QModelIndex idx = popup->currentIndex();

    // Si aucun élément n'est explicitement sélectionné (ex: validation directe),
    // on prend le premier de la liste filtrée
    if (!idx.isValid()) {
        idx = completer->completionModel()->index(0, 0);
    }

    if (!idx.isValid()) return;

    // 3. Récupérer la vraie chaîne complète de cette ligne précise
    QString fullTextToInsert = idx.data(Qt::DisplayRole).toString();

    // --- 4. Insertion dans le texte ---
    QTextCursor tc = getCompletionCursor(editor);

    tc.insertText(fullTextToInsert);

    // --- 5. Positionnement intelligent du curseur à l'intérieur des parenthèses ---
    // Par exemple, se placer juste avant le dernier ')' pour commencer à taper les arguments
    int lastParenthesisIndex = fullTextToInsert.lastIndexOf(')');
    if (lastParenthesisIndex != -1) {
        // Calcule le nombre de caractères entre la fin de la chaîne insérée et la dernière parenthèse
        int offsetFromEnd = fullTextToInsert.length() - lastParenthesisIndex - 1;
        if (offsetFromEnd > 0) {
            tc.movePosition(QTextCursor::Left, QTextCursor::MoveAnchor, offsetFromEnd);
        }
    }

    editor->setTextCursor(tc);
}

QString MainWindow::textUnderCursor() const {
    QTextCursor tc = editor->textCursor();
    tc.select(QTextCursor::WordUnderCursor);
    return tc.selectedText();
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->modifiers() & (Qt::ControlModifier | Qt::MetaModifier)) {
        if (event->key() == Qt::Key_O) {
            openFile();
            return;
        } else if (event->key() == Qt::Key_S) {
            saveSource();
            return;
        } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            if(!editor->toPlainText().isEmpty())
                processCode();
            return;
        }
    }

    QMainWindow::keyPressEvent(event);
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event) {
	bool isEditor = (watched == editor);
	bool isPopup = (completer && watched == completer->popup());
	if (isEditor || isPopup){
		if(event->type() == QEvent::ShortcutOverride) {
			QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
			if(keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter)
			{
				event->accept();
				return true;
			}
		}
		if(event->type() == QEvent::KeyPress) {
			QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
			// 1. Si la popup du completer est visible, on intercepte la navigation
			if (completer && completer->popup()->isVisible()) {
				switch (keyEvent->key()) {
				case Qt::Key_Enter:
				case Qt::Key_Return:
				case Qt::Key_Escape:
				case Qt::Key_Tab:
				case Qt::Key_Backtab:
					// Insère le choix actuel dans l'éditeur
					insertCompletion(completer->currentCompletion());
					completer->popup()->hide();
					return true; // Le completer gère la touche
				default:
					break;
				}
			}

			// 2. Détection du raccourci Ctrl + Espace pour forcer l'affichage
			bool isShortcut = ((keyEvent->modifiers() & Qt::ControlModifier) && keyEvent->key() == Qt::Key_Space);

			if (isShortcut) {
			    const QString prefix = prefixUnderCursor(editor->document(), editor->textCursor().position());
			    if (prefix.size() < 1 || (!prefix.startsWith(QLatin1Char('$')) && prefix.size() < 2)) {
			        completer->popup()->hide();
			    }
			    else if (prefix != completer->completionPrefix()) {
			        completer->setCompletionPrefix(prefix);
			        completer->popup()->setCurrentIndex(completer->completionModel()->index(0, 0));
			    }

				QRect cr = editor->cursorRect();
				cr.setWidth(completer->popup()->sizeHintForColumn(0) + completer->popup()->verticalScrollBar()->sizeHint().width());
				completer->complete(cr);
				return true;
			}
		}
    }

    return QMainWindow::eventFilter(watched, event);
}

static QString openFileDialogNeutral(QWidget *parent, const QString &title, const QString &filter) {
    QFileDialog dlg(parent, title, QString(), filter);
    dlg.setFileMode(QFileDialog::ExistingFile);
    // Tente de neutraliser les règles trop agressives héritées de MainWindow
    dlg.setStyleSheet("QWidget { background-color: palette(window); color: palette(window-text); }");
    if (dlg.exec() == QDialog::Accepted) {
        return dlg.selectedFiles().value(0);
    }
    return {};
}

void MainWindow::openFile() {
    const QString filePath = openFileDialogNeutral(
        this,
        tr("Open file"),
        tr("Cairo Files (*.cairo);;Text Files (*.txt)")
    );
    if (filePath.isEmpty()) return;

    _openFilename(filePath);
}

void MainWindow::openFilename(QString filePath) {
	_openFilename(filePath);
}

void MainWindow::_openFilename(QString filePath) {
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        editor->setPlainText(in.readAll());
        file.close();

        if (!highlighter) {
                highlighter = new CairoDslHighlighter(editor->document());
            }

		// Scanner le fichier et ses includes pour récupérer les symboles runtime
		QSet<QString> modules;
		QSet<QString> variables;
		QSet<QString> visited;
		scanFileAndIncludes(filePath, modules, variables, visited);

		// Injecter les symboles dans l'highlighter
		highlighter->setDynamicSymbols(modules, variables);


        currentFilePath = filePath;
        qDebug() << "Current Filepath : " << currentFilePath;
        filenameLabel->setText(QFileInfo(filePath).fileName());
        clearOutput();
    } else {
        addLocalMessage(Error, tr("Impossible to read file."));
    }
}

namespace {

QString execNeutralFileDialog(
    QWidget *parent,
    QFileDialog::AcceptMode acceptMode,
    QFileDialog::FileMode fileMode,
    const QString &title,
    const QString &initialPath,
    const QString &filter,
    const QString &defaultSuffix = {})
{
    QFileDialog dlg(parent, title, initialPath, filter);
    dlg.setAcceptMode(acceptMode);
    dlg.setFileMode(fileMode);
    dlg.setOption(QFileDialog::DontUseNativeDialog, false);

    if (!defaultSuffix.isEmpty()) {
        dlg.setDefaultSuffix(defaultSuffix);
    }

    // Neutralise les règles trop agressives héritées de MainWindow
    dlg.setStyleSheet(
        "QWidget { background-color: palette(window); color: palette(window-text); }"
    );

    if (dlg.exec() != QDialog::Accepted) {
        return {};
    }
    return dlg.selectedFiles().value(0);
}

} // namespace

bool MainWindow::_writeSourceFile(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        addLocalMessage(Error, "Impossible to save the file.");
        return false;
    }

    QTextStream out(&file);
    out << editor->toPlainText();
    file.close();

    currentFilePath = filePath;
    filenameLabel->setText(QFileInfo(filePath).fileName());
    return true;
}

void MainWindow::saveSource() {
    QString filePath = currentFilePath;
    if (filePath.isEmpty()) {
        filePath = execNeutralFileDialog(
            this,
            QFileDialog::AcceptSave,
            QFileDialog::AnyFile,
            tr("Save As"),
            QStringLiteral("untitled.cairo"),
            tr("Cairo Files (*.cairo)"),
            QStringLiteral("cairo")
        );
        if (filePath.isEmpty()) return;
    }

    _writeSourceFile(filePath);
}

void MainWindow::saveSourceAs() {
    const QString initialPath = currentFilePath.isEmpty()
        ? QStringLiteral("untitled.cairo")
        : currentFilePath;

    const QString filePath = execNeutralFileDialog(
        this,
        QFileDialog::AcceptSave,
        QFileDialog::AnyFile,
        tr("Save As"),
        initialPath,
        tr("Cairo Files (*.cairo)"),
        QStringLiteral("cairo")
    );
    if (filePath.isEmpty()) return;

    _writeSourceFile(filePath);
}

// Remplacement du Fetch CGI par l'appel Bibliothèque
void MainWindow::processCode() {
    clearMessages();
    clearOutput();
    addLocalMessage(Run, tr("Processing code"));

    applyEnvironmentProfile();

    // Appel direct à la lib C++ au lieu de la requête HTTP
    QList<struct MessageItem> msgs;
    QByteArray out;
    bool is_xml = true;
    int ret = processlib(editor->toPlainText(), currentFilePath, msgs, out, is_xml, &width, &height);
    
    processXmlResponse(msgs, out, is_xml, ret);
}

void MainWindow::processXmlResponse(QList<struct MessageItem> &msg, const QByteArray &out, bool is_xml, int ret) {
    if(ret == 0)
    {
		if (is_xml) {
			displayOutputSvg(out);
		} else {
			displayOutputPng(out);
		}
    }

    // Traitement des messages (<msgs><msg>...)
    clearMessages();
    for(auto it = msg.cbegin(); it != msg.cend(); it++)
    {
    	addMessage(*it);
    }
    applyFilters();
}

void MainWindow::displayOutputSvg(const QByteArray &svgData) {

	QImage image = renderSVGWithLibrsvg(svgData, width, height);

    outputDisplay->setPixmap(QPixmap::fromImage(image));
    currentOutputData = svgData;
    currentOutputType = "svg";
    saveOutputBtn->setEnabled(true);
}

void MainWindow::displayOutputPng(const QByteArray &pngData) {
    QPixmap pixmap;
    if (!pixmap.loadFromData(pngData, "PNG")) {
        addLocalMessage(Error, tr("Impossible to read PNG output."));
        saveOutputBtn->setEnabled(false);
        return;
    }

    outputDisplay->setPixmap(pixmap);
    currentOutputData = pngData;
    currentOutputType = "png";
    saveOutputBtn->setEnabled(true);
}

void MainWindow::saveOutput() {
    if (currentOutputData.isEmpty()) return;

    const bool isSvg = (currentOutputType == QStringLiteral("svg"));
    const QString filter = isSvg
        ? tr("SVG Image (*.svg)")
        : tr("PNG Image (*.png)");
    const QString defaultSuffix = isSvg
        ? QStringLiteral("svg")
        : QStringLiteral("png");

    QString defaultName = QFileInfo(currentFilePath).completeBaseName();
    if (defaultName.isEmpty()) {
        defaultName = QStringLiteral("output");
    }
    defaultName += QLatin1Char('.') + defaultSuffix;

    const QString filePath = execNeutralFileDialog(
        this,
        QFileDialog::AcceptSave,
        QFileDialog::AnyFile,
        tr("Save the output"),
        defaultName,
        filter,
        defaultSuffix
    );
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        addLocalMessage(Error, "Impossible to save the output file.");
        return;
    }

    file.write(currentOutputData);
    file.close();
}

void MainWindow::clearMessages() {
    messagesList->clear();
}

void MainWindow::addMessage(const MessageItem &msg) {
    QString stateIcon = "•";
    QString borderStyle = "border-left: 3px solid #777;";

    if (msg.state == Ready || msg.state == Finished) {
        stateIcon = "✓";
        borderStyle = "border-left: 3px solid #4caf50;";
    } else if (msg.state == Error || msg.state == ParseError) {
        stateIcon = "✗";
        borderStyle = "border-left: 3px solid #f44336; background-color: #351f20;";
    } else if (msg.state == Run || msg.state == Message) {
        stateIcon = "▶";
    }

    QString posStr;
    if(msg.filename.isEmpty() == false)
    {
    	posStr = msg.filename + " ";
    }
    if (msg.firstLine != -1) {
        if (msg.lastLine == -1) {
            posStr += QString(tr("line")+" %1:%2").arg(msg.firstLine).arg(msg.firstColumn);
        } else {
            posStr += QString("L%1:%2 → L%3:%4").arg(msg.firstLine).arg(msg.firstColumn).arg(msg.lastLine).arg(msg.lastColumn);
        }
    }

    QListWidgetItem *item = new QListWidgetItem(messagesList);
    item->setText(QString("%1  %2  %3\n%4").arg(stateIcon, _Op_get_running_state_string(msg.state), posStr, msg.text));
    
    // Sauvegarde des données de position dans l'élément de liste
    item->setData(Qt::UserRole + 1, msg.firstLine);
    item->setData(Qt::UserRole + 2, msg.firstColumn);
    item->setData(Qt::UserRole + 3, msg.lastLine);
    item->setData(Qt::UserRole + 4, msg.lastColumn);
    item->setData(Qt::UserRole + 5, msg.filename);
    item->setData(Qt::UserRole + 6, msg.state); // Stockage de l'enum

    messagesList->addItem(item);
}

void MainWindow::addLocalMessage(OpRunningState state, const QString &text) {
    MessageItem item;
    item.state = state;
    item.text = text;
    addMessage(item);
}

// Clic sur un message -> Selectionne le code correspondant dans l'éditeur
void MainWindow::onMessageClicked(QListWidgetItem *item) {
	QString filename = item->data(Qt::UserRole + 5).toString();
	if(filename.isEmpty() == false)
		return;//Not a message from main file, so we cannot highlight position in editor.
    int firstLine = item->data(Qt::UserRole + 1).toInt();
    int firstColumn = item->data(Qt::UserRole + 2).toInt();
    int lastLine = item->data(Qt::UserRole + 3).toInt();
    int lastColumn = item->data(Qt::UserRole + 4).toInt();

    if (firstLine > 0) {
        selectEditorPosition(firstLine, firstColumn, lastLine, lastColumn + 1);//last column est le début de la dernière colonne. +1 est la fin de la colonne, début de la suivante. Pour entourer la sélection, besoin de la fin !
    }
}

void MainWindow::selectEditorPosition(int firstLine, int firstColumn, int lastLine, int lastColumn) {
    QTextDocument *doc = editor->document();
    if (!doc || firstLine <= 0) {
        return;
    }

    QTextBlock startBlock = doc->findBlockByNumber(firstLine - 1);
    if (!startBlock.isValid()) {
        return;
    }

    // block.length() inclut le '\n' final (sauf dernier bloc), donc max index valide = length() - 1
    int maxStartCol = qMax(0, startBlock.length() - 1);
    int startCol = qBound(0, firstColumn - 1, maxStartCol);
    int startPos = startBlock.position() + startCol;

    int endPos = startPos;
    if (lastLine > 0 && lastColumn > 0) {
        QTextBlock endBlock = doc->findBlockByNumber(lastLine - 1);
        if (endBlock.isValid()) {
            int maxEndCol = qMax(0, endBlock.length() - 1);
            int endCol = qBound(0, lastColumn - 1, maxEndCol);
            endPos = endBlock.position() + endCol;
        }
    }

    QTextCursor cursor(doc);
    cursor.setPosition(startPos);
    cursor.setPosition(endPos, QTextCursor::KeepAnchor);

    editor->setTextCursor(cursor);
    editor->ensureCursorVisible();
    editor->setFocus();
}

// Vide le conteneur de résultat et réinitialise l'état
void MainWindow::clearOutput() {
    // 1. Vide le contenu de la zone d'affichage
    outputDisplay->clear();

    // 2. Affiche le placeholder
    showOutputPlaceholder(tr("No result to display"));

    // 3. Réinitialise les variables de sortie
    currentOutputData.clear();
    currentOutputType.clear();

    // 4. Désactive le bouton de sauvegarde
    saveOutputBtn->setEnabled(false);
}

// Affiche un texte indicatif dans le composant de rendu
void MainWindow::showOutputPlaceholder(const QString &text) {
    outputDisplay->setText(text);
    outputDisplay->setStyleSheet("color: #777777; font-style: italic; background-color: #ffffff;");
    outputDisplay->setAlignment(Qt::AlignCenter);
}

// Met à jour le label affichant le nom du fichier ouvert
void MainWindow::updateFilename() {
    if (currentFilePath.isEmpty()) {
        filenameLabel->setText(tr("No File"));
    } else {
        filenameLabel->setText(QFileInfo(currentFilePath).fileName());
    }
}


void MainWindow::loadEnvironmentProfiles()
{
    QSettings settings("CairoDSL", "CairoDSL");

    QStringList profiles =
        settings.value("Environment/ProfileNames").toStringList();

    if (profiles.isEmpty()) {
        profiles << tr("Default");
        settings.setValue("Environment/ProfileNames", profiles);
    }

    {
        QSignalBlocker blocker(environmentProfileCombo);

        environmentProfileCombo->clear();
        environmentProfileCombo->addItems(profiles);

        QString lastProfile =
            settings.value("Environment/LastProfile").toString();

        int index = environmentProfileCombo->findText(lastProfile);
        if (index < 0)
            index = 0;

        environmentProfileCombo->setCurrentIndex(index);
        currentEnvironmentProfile =
            environmentProfileCombo->currentText();
    }

    loadEnvironmentProfile();

    settings.setValue("Environment/LastProfile",
                      currentEnvironmentProfile);
}

void MainWindow::loadEnvironmentProfile()
{
    QSignalBlocker blocker(environmentTable);

    environmentTable->setRowCount(0);

    if (currentEnvironmentProfile.isEmpty())
        return;

    QSettings settings("CairoDSL", "CairoDSL");
    settings.beginGroup(
        "Environment/Profiles/" + currentEnvironmentProfile);

    const QStringList names = settings.childKeys();

    for (const QString &name : names) {
        int row = environmentTable->rowCount();
        environmentTable->insertRow(row);

        environmentTable->setItem(
            row, 0, new QTableWidgetItem(name));

        environmentTable->setItem(
            row, 1,
            new QTableWidgetItem(settings.value(name).toString()));
    }

    settings.endGroup();
}

void MainWindow::saveEnvironmentProfiles()
{
    if (currentEnvironmentProfile.isEmpty())
        return;

    QSettings settings("CairoDSL", "CairoDSL");

    settings.beginGroup(
        "Environment/Profiles/" + currentEnvironmentProfile);

    // Remplace les valeurs enregistrées par le contenu actuel du tableau.
    settings.remove("");

    const QRegularExpression validName(
        "^[A-Za-z_][A-Za-z0-9_]*$");

    for (int row = 0; row < environmentTable->rowCount(); ++row) {
        QTableWidgetItem *nameItem = environmentTable->item(row, 0);
        QTableWidgetItem *valueItem = environmentTable->item(row, 1);

        if (!nameItem)
            continue;

        QString name = nameItem->text().trimmed();

        if (!validName.match(name).hasMatch())
            continue;

        // Évite qu'une variable dupliquée écrase silencieusement
        // une autre ligne du tableau.
        bool duplicate = false;
        for (int previous = 0; previous < row; ++previous) {
            QTableWidgetItem *previousItem =
                environmentTable->item(previous, 0);

            if (previousItem &&
                previousItem->text().trimmed() == name) {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
            continue;

        settings.setValue(
            name, valueItem ? valueItem->text() : QString());
    }

    settings.endGroup();

    settings.setValue("Environment/LastProfile",
                      currentEnvironmentProfile);

    settings.sync();
}


void MainWindow::onEnvironmentProfileChanged(int index)
{
    if (index < 0)
        return;

    QString newProfile = environmentProfileCombo->itemText(index);

    if (newProfile == currentEnvironmentProfile)
        return;

    // Sauvegarde le tableau de l'ancien profil avant de le remplacer.
    saveEnvironmentProfiles();

    currentEnvironmentProfile = newProfile;

    loadEnvironmentProfile();

    QSettings settings("CairoDSL", "CairoDSL");
    settings.setValue("Environment/LastProfile",
                      currentEnvironmentProfile);
}

void MainWindow::addEnvironmentProfile()
{
    bool ok = false;

    QInputDialog dialog(this);
    dialog.setWindowTitle(tr("New profile"));
    dialog.setLabelText(tr("Profile name :"));
    dialog.setInputMode(QInputDialog::TextInput);
    dialog.setStyleSheet(
        "QInputDialog {"
        "  background-color: #202124;"
        "  color: #eeeeee;"
        "}"
        "QLabel {"
        "  color: #eeeeee;"
        "}"
        "QLineEdit {"
        "  background-color: #333333;"
        "  color: #eeeeee;"
        "  selection-background-color: #264f78;"
        "  selection-color: #ffffff;"
        "  border: 1px solid #555555;"
        "  padding: 4px;"
        "}"
    );

    if (dialog.exec() != QDialog::Accepted)
        return;

    QString name = dialog.textValue().trimmed();

    if (!ok || name.isEmpty())
        return;

    if (name.contains('/') || name.contains('\\')) {
        QMessageBox::warning(
            this, tr("Invalid name"),
            tr("Profile name can't contain separator."));
        return;
    }

    if (environmentProfileCombo->findText(name) >= 0) {
        QMessageBox::warning(
            this, tr("Existing profile"),
            tr("Another profile with this name already exist."));
        return;
    }

    saveEnvironmentProfiles();

    QSettings settings("CairoDSL", "CairoDSL");

    QStringList profiles =
        settings.value("Environment/ProfileNames").toStringList();

    profiles << name;
    settings.setValue("Environment/ProfileNames", profiles);

    environmentProfileCombo->addItem(name);
    environmentProfileCombo->setCurrentIndex(
        environmentProfileCombo->count() - 1);
}

void MainWindow::deleteEnvironmentProfile()
{
    if (environmentProfileCombo->count() <= 1) {
        QMessageBox::information(
            this, tr("Impossible to delete"),
            tr("There must at least exist one profile"));
        return;
    }

    QString name = currentEnvironmentProfile;

    auto answer = QMessageBox::question(
        this, tr("Delete Profile"),
        QString(tr("Delete profile")+" « %1 » ?").arg(name));

    if (answer != QMessageBox::Yes)
        return;

    saveEnvironmentProfiles();

    QSettings settings("CairoDSL", "CairoDSL");

    QStringList profiles =
        settings.value("Environment/ProfileNames").toStringList();

    profiles.removeAll(name);

    settings.setValue("Environment/ProfileNames", profiles);
    settings.remove("Environment/Profiles/" + name);

    {
        QSignalBlocker blocker(environmentProfileCombo);

        int index = environmentProfileCombo->currentIndex();
        environmentProfileCombo->removeItem(index);

        currentEnvironmentProfile =
            environmentProfileCombo->currentText();
    }

    loadEnvironmentProfile();

    settings.setValue("Environment/LastProfile",
                      currentEnvironmentProfile);

    saveEnvironmentProfiles();
}

void MainWindow::addEnvironmentVariable()
{
    int row = environmentTable->rowCount();
    environmentTable->insertRow(row);

    auto *nameItem = new QTableWidgetItem();
    auto *valueItem = new QTableWidgetItem();

    environmentTable->setItem(row, 0, nameItem);
    environmentTable->setItem(row, 1, valueItem);

    environmentTable->setCurrentCell(row, 0);
    environmentTable->editItem(nameItem);
}

void MainWindow::removeEnvironmentVariable()
{
    int row = environmentTable->currentRow();

    if (row < 0)
        return;

    environmentTable->removeRow(row);
    saveEnvironmentProfiles();
}


void MainWindow::applyEnvironmentProfile()
{
    saveEnvironmentProfiles();

    const QRegularExpression validName(
        "^[A-Za-z_][A-Za-z0-9_]*$");

    QStringList newManagedVariables;

    // Récupère les variables valides du profil actif.
    for (int row = 0; row < environmentTable->rowCount(); ++row) {
        QTableWidgetItem *nameItem = environmentTable->item(row, 0);
        QTableWidgetItem *valueItem = environmentTable->item(row, 1);

        if (!nameItem)
            continue;

        QString name = nameItem->text().trimmed();

        if (!validName.match(name).hasMatch())
            continue;

        if (newManagedVariables.contains(name))
            continue;

        QByteArray nameBytes = name.toUtf8();
        QByteArray valueBytes =
            valueItem ? valueItem->text().toUtf8() : QByteArray();

        if (qputenv(nameBytes.constData(), valueBytes))
            newManagedVariables << name;
    }

    // Retire les variables du précédent profil qui ne sont plus utilisées.
    for (const QString &oldName : managedEnvironmentVariables) {
        if (!newManagedVariables.contains(oldName)) {
            QByteArray nameBytes = oldName.toUtf8();
            qunsetenv(nameBytes.constData());
        }
    }

    managedEnvironmentVariables = newManagedVariables;
}

