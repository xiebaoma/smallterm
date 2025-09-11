// 1. 创建一个自定义的 QLabel 类，例如 MyGradientLabel.h
#ifndef MYGRADIENTLABEL_H
#define MYGRADIENTLABEL_H

#include <QLabel>
#include <QPainter>
#include <QLinearGradient>

class MyGradientLabel : public QLabel
{
    Q_OBJECT
public:
    explicit MyGradientLabel(const QString &text = "", QWidget *parent = nullptr)
        : QLabel(text, parent)
    {}

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // 获取文字的矩形区域
        QFontMetrics fm(font());
        QRect textRect = fm.boundingRect(rect(), alignment(), text());

        // 计算每个字的宽度（这是一个简化的假设，更精确需要逐字测量）
        // 对于中文，通常每个字的宽度是近似相等的
        int charWidth = textRect.width() / text().length();
        int currentX = textRect.left();

        for (int i = 0; i < text().length(); ++i) {
            QString character = text().at(i);
            // 计算当前字符的渐变区域
            QRect charRect(currentX, textRect.top(), charWidth, textRect.height());

            QLinearGradient linearGradient(charRect.topLeft(), charRect.bottomLeft()); // 垂直渐变
            linearGradient.setColorAt(0, QColor("#17648e")); /* 顶部是蓝色 */
            linearGradient.setColorAt(1, Qt::black);         // 底部是黑色

            QPen pen;
            pen.setBrush(linearGradient); // 将渐变刷子应用于画笔
            painter.setPen(pen);

            painter.setFont(font());
            painter.drawText(charRect, alignment() | Qt::TextDontClip, character);

            currentX += charWidth;
        }

        // 如果你还想保留 QLabel 的其他绘制，可以调用基类的 paintEvent
        // QLabel::paintEvent(event); // 注意这可能会覆盖你的绘制，谨慎使用或调整
    }
};

#endif // MYGRADIENTLABEL_H
