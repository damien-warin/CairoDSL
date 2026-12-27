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

#include <QApplication>
#include <QLoggingCategory>
#include "mainwindow.h"
#include <QTranslator>
#include <QLocale>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QCoreApplication>

#include <OpProgram.h>

extern "C"
{
#include <CanvaCtx.h>
#include <OpCanva.h>
#include <parser.tab.h>

#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)
}

int main(int argc, char *argv[]) {

	QLoggingCategory::setFilterRules(
	        "*.debug=false\n"
	        "*.trace=false\n"
	    );

    QApplication app(argc, argv);
    QCoreApplication::setApplicationVersion(TOSTRING(VERSION));
    QCoreApplication::setApplicationName("CairoDSL");

    QTranslator translator;

	// Vérifier si la langue système est le français
	if (QLocale::system().language() == QLocale::French) {
		// Charger le fichier de traduction français (.qm)
		// (Le fichier peut être dans les ressources Qt "qrc" ou sur le disque)
		bool loaded = translator.load(":/i18n/cairodsl.qm");
		if (loaded) {
			app.installTranslator(&translator);
			qDebug() << "Langue française chargée avec succès.";
		} else {
			qDebug() << "Échec du chargement de la traduction française, passage à l'anglais par défaut.";
		}
	} else {
		qDebug() << "Langue système non française, affichage en anglais par défaut.";
	}

    std::setlocale(LC_ALL, "C");//Rétablie la locale "C" globale pour le parsing "classique" des nombre à virgule.

    QCommandLineParser parser;
    //parser.setApplicationDescription(QStringLiteral("Exemple de parsing avec Qt"));
    parser.addHelpOption();    // Ajoute -h / --help automatiquement
    parser.addVersionOption(); // Ajoute -v / --version automatiquement
    parser.addPositionalArgument(QStringLiteral("filename"), QStringLiteral("Input File"));
    parser.process(app);

    MainWindow w;
    w.setWindowTitle("Cairo DSL Editor");
    w.show();
    const QStringList args = parser.positionalArguments();
    if (args.isEmpty() == false) {
		const QString filename = args.first();

		w.openFilename(filename);
    }

    QIcon icon(":/icons/cairodsl.png");

    app.setWindowIcon(icon);
    return app.exec();
}
