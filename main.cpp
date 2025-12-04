#include "asctoblfconverter.h"
#include <QApplication>
#include <QMessageBox>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 创建转换器实例
    AscToBlfConverter converter;

    // 连接信号槽处理转换结果
    QObject::connect(&converter, &AscToBlfConverter::errorOccurred,
                     [](const QString &msg) {
        QMessageBox::critical(nullptr, "转换错误", msg);
    });

    QObject::connect(&converter, &AscToBlfConverter::progressUpdated,
                     [](int progress) {
        qDebug() << "转换进度: " << progress << "%";
    });

    QObject::connect(&converter, &AscToBlfConverter::conversionFinished,
                     [](bool success) {
        if (success) {
            QMessageBox::information(nullptr, "转换完成", "ASC文件已成功转换为BLF文件");
        }
        qApp->quit();  // 转换完成后退出
    });

    // 使用实际的文件路径
    QString ascFilePath = "C:/Users/26593/Desktop/2025102317.asc";
    QString blfFilePath = "C:/Users/26593/Desktop/214514.blf";
    // 执行转换（示例文件路径）
    converter.convert(ascFilePath, blfFilePath);

    return a.exec();
}
