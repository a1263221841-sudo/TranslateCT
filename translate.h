#ifndef TRANSLATE_H
#define TRANSLATE_H

#include <QWidget>
#include <QMessageBox>
#include <QNetworkAccessManager> //文件请示方法管理类
#include <QNetworkReply> //网页应答数据的类型,提供数据获取的方法
#include <QNetworkRequest> //网页请求管理'

#include <QRandomGenerator>   // 用于 QRandomGenerator
#include <QUrlQuery>          // 用于 QUrlQuery
#include <QUrl>               // 如果尚未包含，建议也加上
#include <QCoreApplication>
#include <QtCore>  // 也可以直接包含 <QCoreApplication>

#include <QJsonDocument>//json文本
#include <QJsonArray> //Json数组
#include <QJsonObject> //Json对象
#include <QJsonValue> //Json 的value数值
//处理日志
#include <QFile>  //用于文件操作
#include <QTextStream> //用于文本流操作

#include <QCloseEvent> //关闭时间
#include <QPainter> //用于重绘窗口


QT_BEGIN_NAMESPACE
namespace Ui { class Translate; }
QT_END_NAMESPACE

class Translate : public QWidget
{
    Q_OBJECT

public:
    Translate(QWidget *parent = nullptr);
    ~Translate();
    //网络访问管理指针,用于发送网络请求
    QNetworkAccessManager *manager;

    //重写closeEvent函数,当窗口关闭时调用该函数
    void closeEvent(QCloseEvent *enent)override;

    //重绘窗口
    void paintEvent(QPaintEvent *event)override;

private slots:
    void on_pushButton_Translate_clicked();

    void on_pushButton_Clear_clicked();

    //处理网络相应的槽函数,当网络请求完成并收到相应时会调用此函数
    void ReplyFunc(QNetworkReply *);

private:
    Ui::Translate *ui;
};
#endif // TRANSLATE_H
