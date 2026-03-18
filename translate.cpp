#include "translate.h"
#include "ui_translate.h"
#include <QSslSocket>
#include <QDebug>


Translate::Translate(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translate)
{
    ui->setupUi(this);

    setFixedSize(this->width(),this->height());

    //设置窗口颜色
    this->setStyleSheet("background-color:#f0f0f0");

    qDebug() << "支持SSL版本:" << QSslSocket::sslLibraryBuildVersionString();
    qDebug() << "运行时SSL版本:" << QSslSocket::sslLibraryVersionString();
    qDebug() << "SSL支持状态:" << QSslSocket::supportsSsl();
    qDebug() << "构建时SSL版本:" << QSslSocket::sslLibraryBuildVersionString();
    qDebug() << "运行时SSL版本:" << QSslSocket::sslLibraryVersionString();
    //设置下拉框控件样式
    ui->comboBox_CE->setStyleSheet(
                "QComboBox {"
                "background-color:white;"
                "border: 1px solid #ccc;"
                "border-radius:5px;"
                "padding:5px;"
                "min-height:26px;"
                "}"
                "QComboBox::drop-drow{"
                "subcontrol-origin:padding;"
                "subcontrol-position:right center;"
                "width:20px;"
                "border-left:1px solid #ccc;"
                "}"
                );

    //设置命令按扭样式
    ui->pushButton_Translate->setStyleSheet(
                "QPushButton{"
                "background-color:#4ACF50;"
                "color:white;"
                "border-radius:5px;"
                "padding:10px;"
                "min-height:15px;"
                "}"
                "QPushButton:hover{"
                "background-color:#45a049;"
                "}"
                );

    ui->pushButton_Clear->setStyleSheet("QPushButton{"
                                           "background-color:#f44336;"
                                           "color:white;"
                                           "border-radius:5px;"
                                           "padding:10px;"
                                           "min-height:15px;"
                                           "}"
                                           "QPushButton:hover{"
                                           "background-color:#d32f2f;"
                                           "}"
                                           );

    //创建QNetworkAccessManger对象,用于管理网络请求,将当前窗口作为其父对象
    manager=new QNetworkAccessManager(this);
     // 连接信号与槽，当网络请求完成（finished信号）时，调用ReplyFunc槽函数处理响应，实现异步接收数据
    connect(manager,&QNetworkAccessManager::finished,this,&Translate::ReplyFunc);

}



//重绘窗口

void Translate::paintEvent(QPaintEvent *event)
{
    //标记未使用的参数,避免编译器警告
    Q_UNUSED(event);

    // 创建线性渐变对象
     QPainter painter(this);
        // 渐变方向：从左上角到右下角
        QLinearGradient gradient(0,0,width(),height());

        // 设置渐变颜色
        gradient.setColorAt(0,Qt::green);     //
        gradient.setColorAt(1,Qt::blue);   // 终止（100%）为蓝色

        // 用渐变填充整个控件背景
        painter.fillRect(rect(),gradient);

}
Translate::~Translate()
{
    delete ui;
}
void Translate::on_pushButton_Translate_clicked()
{
    // 1. 获取用户输入的文本
        QString q = ui->textEdit_InputText->toPlainText();
        if (q.isEmpty()) {
            QMessageBox::warning(this, "警告", "请输入要翻译的文本");
            return;
        }
        // 2. 设置 API 参数
            QString appid = "20260318002575274";          // 你的 appid
            QString secretKey = "2X9K207Hf8DmYOpo5Ujt";   // 你的密钥
            QString salt = QString::number(QRandomGenerator::global()->generate()); // 随机盐值
            QString from = "auto";                         // 自动检测源语言
            QString to = (ui->comboBox_CE->currentText() == "中文翻译英文") ? "en" : "zh";

            // 3. 计算签名：appid + q + salt + secretKey 的 MD5 值（32位小写）
            QString signBase = appid + q + salt + secretKey;
            QByteArray hash = QCryptographicHash::hash(signBase.toUtf8(), QCryptographicHash::Md5);
            QString sign = QString(hash.toHex());

            // 4. 构造完整的请求 URL（使用 QUrlQuery 自动对 q 进行 URL 编码）
            QUrl url("https://fanyi-api.baidu.com/api/trans/vip/translate");
            QUrlQuery query;
            query.addQueryItem("q", q);           // 自动编码
            query.addQueryItem("from", from);
            query.addQueryItem("to", to);
            query.addQueryItem("appid", appid);
            query.addQueryItem("salt", salt);
            query.addQueryItem("sign", sign);
            url.setQuery(query);

            // 5. 发送 GET 请求
            QNetworkRequest request(url);
            manager->get(request);
//    //构造翻译api请求url
//    QString StrAPI="https://fanyi-api.baidu.com/api/trans/vip/translate?q=apple"
//            +ui->textEdit_InputText->toPlainText().toUtf8()+"&from=auto&appid=20260318002575274&salt=2X9K207Hf8DmYOpo5Ujt";

//    //计算签名sign
//    QString MD5;

//    //拼接用于计算签名的字符串,
//    QString appid = "20260318002575274";
//    QString secretKey = "2X9K207Hf8DmYOpo5Ujt";
//    QString q = ui->textEdit_InputText->toPlainText(); // 原始文本
//    QString salt = QString::number(QRandomGenerator::global()->generate()); // 随机数作为 salt
//    QString from = "auto";
//    QString to = "zh";

//    //QString passWD="20260318002575274"+ui->textEdit_InputText->toPlainText().toUtf8()+"2X9K207Hf8DmYOpo5Ujt";
//    QByteArray str;

//    // 使用QCryptographicHash计算MD5哈希值
//    str=QCryptographicHash::hash(passWD.toUtf8(),QCryptographicHash::Md5);
//    // 将签名拼接到请求URL后面
//       StrAPI=StrAPI+MD5;

//       // 根据下接框的选择确定目标语言，并接收到请求URL后面
//       if(ui->comboBox_CE->currentText()=="中文翻译英文")
//       {
//           StrAPI=StrAPI+"&to=en";
//       }
//       else
//       {
//           StrAPI=StrAPI+"&to=zh";
//       }

//       QNetworkRequest request; // 创建网络请求对象
//       request.setUrl(QUrl(StrAPI)); // 设置请求的URL

//       manager->get(request);

}

void Translate::on_pushButton_Clear_clicked()
{
    ui->textEdit_Record->clear();// 清空翻译记录文本编辑框控件
}

void Translate::closeEvent(QCloseEvent *event)
{
    QString strText=ui->textEdit_Record->toPlainText();

    // 打开指定的文本文件 ，以追加写入
       QFile file("logfile.txt");
       if(file.open(QIODevice::Append|QIODevice::Text))
       {
           QTextStream out(&file);

           out<<strText<<"\n";

           file.close();
       }

       // 接受关闭事件，允许窗口关闭
       event->accept();


}

void Translate::ReplyFunc(QNetworkReply *reply)
{
    ui->textEdit_Result->clear();  // 清空显示翻译结果的文本编辑框
       QString strAll=reply->readAll(); // 读取网络响应的全部内核（JSON格式）

       // 解析JSON数据
       QJsonParseError jsonError;
       QJsonDocument json=QJsonDocument::fromJson(strAll.toUtf8(),&jsonError);

       if(jsonError.error==QJsonParseError::NoError) // 检查JSON解析是否出错
       {
           if(json.isObject()) // 检查JSON数据是否为对象类型
           {
               QJsonObject rootobj=json.object(); // 获取根JSON对象
               if(rootobj.contains("trans_result")) // 检查根对象是否包trans_result字段
               {
                   QJsonValue resultValue=rootobj.value(QString("trans_result"));
                   QString strMean="";
                   QJsonArray array=resultValue.toArray(); // 将值转换为JSON数组

                   for(int i=0;i<array.size();i++)
                   {
                       QJsonObject explains=array.at(i).toObject(); // 获取数组中的每个对象
                       if(explains.contains("dst")) // 检查对象是否包含dst字段
                       {
                           QJsonValue dst=explains.value(QString("dst")); // 获取dst字段的值
                           strMean+=dst.toString(); // 将翻译结果拼接起来
                       }
                   }
                   ui->textEdit_Result->append(strMean); // 将翻译结果显示在文本编辑框当中。
               }
           }
       }

       // 将等待翻译文本和翻译结果添加到翻译记录文本编辑框控件中
       ui->textEdit_Record->append(ui->textEdit_InputText->toPlainText()+" "+ ui->textEdit_Result->toPlainText());

}
