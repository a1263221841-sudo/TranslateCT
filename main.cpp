#include "translate.h"

#include <QApplication>

int main(int argc, char *argv[])
{
  QCoreApplication::setAttribute(Qt::AA_UseSchannel);
    QApplication a(argc, argv);
    Translate w;
    w.show();
    return a.exec();
}
