#include "mongestionnaireapp.h"
#include "threadgestionnaire.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MonGESTIONNAIREapp fenetre;
    fenetre.setWindowTitle("TAskFolD");
    fenetre.resize(800, 600);
    fenetre.show();

    ThreadGestionnaire thread;
    thread.start(); // Démarrage du thread

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "MonGESTIONNAIREapp_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            app.installTranslator(&translator);
            break;
        }
    }

    const int code = app.exec();
    thread.requestInterruption(); // Arrêt propre du thread de fond
    thread.wait();
    return code;
}
