#include "ui/MainWindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QIcon>

#include <cstdio>

extern "C" {
#include <libavutil/log.h>
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // The application name also names the settings file
    // (~/.config/adscutter/AdsCutter.conf): it stays, and the display name
    // is what users see.
    QApplication::setApplicationName(QStringLiteral("AdsCutter"));
    QApplication::setApplicationDisplayName(QStringLiteral("Benji's Ads Cutter"));
    QApplication::setApplicationVersion(QStringLiteral(ADSCUTTER_VERSION));
    QApplication::setOrganizationName(QStringLiteral("adscutter"));
    // Used as the Wayland app_id; must match the .desktop file name.
    QGuiApplication::setDesktopFileName(QStringLiteral("adscutter"));
    // Wayland compositors take the icon from the .desktop file; X11 and
    // the About box need it set on the application.
    QApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("adscutter")));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Cut ads out of TV recordings without re-encoding."));
    parser.addHelpOption();
    // Not addVersionOption(): it prints the application name, which stays
    // "AdsCutter" for the settings file.
    QCommandLineOption version(QStringLiteral("version"), QStringLiteral("Displays version information."));
    parser.addOption(version);
    QCommandLineOption verbose({QStringLiteral("v"), QStringLiteral("verbose")},
                               QStringLiteral("Print FFmpeg diagnostics."));
    parser.addOption(verbose);
    parser.addPositionalArgument(QStringLiteral("file"), QStringLiteral("Recording to open."), QStringLiteral("[file]"));
    parser.process(app);
    if (parser.isSet(version)) {
        std::printf("%s %s\n", qPrintable(QApplication::applicationDisplayName()),
                    qPrintable(QApplication::applicationVersion()));
        return 0;
    }

    // Broadcast recordings start mid-stream, which makes decoders complain
    // loudly about missing references. Keep FFmpeg quiet unless asked.
    av_log_set_level(parser.isSet(verbose) ? AV_LOG_INFO : AV_LOG_FATAL);

    adscutter::MainWindow window;
    window.show();

    const QStringList args = parser.positionalArguments();
    if (!args.isEmpty())
        window.openFile(args.first());

    return app.exec();
}
