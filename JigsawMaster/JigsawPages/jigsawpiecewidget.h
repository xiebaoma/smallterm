#ifndef JIGSAWPIECEWIDGET_H
#define JIGSAWPIECEWIDGET_H

#include <QLabel>
#include <QMouseEvent>
#include <QWidget>

class JigsawPieceWidget : public QLabel
{
    Q_OBJECT

public:
    explicit JigsawPieceWidget(QWidget* parent = nullptr);
    ~JigsawPieceWidget();

    // 设置目标Label用于吸附检测
    void setTargetLabel(QLabel* targetLabel);
    // 启用/禁用吸附功能
    void setSnapEnabled(bool enabled);
    // 获取是否正在吸附
    bool isSnapped() const;

    QLabel* m_correctLabel;   //正确的label
    bool isCorrect;           //是否归位的bool变量
signals:
    void correct();
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QPoint m_dragStartPosition;
    bool m_dragging;
    QLabel* m_targetLabel;    // 目标Label
    bool m_snapEnabled;       // 是否启用吸附
    bool m_isSnapped;         // 是否已吸附
    QPoint m_originalPosition; // 原始位置
    // 检查是否在目标Label区域内
    bool isInTargetArea(const QPoint& pos) const;
    // 吸附到目标Label
    void snapToTarget();
    // 恢复到原始位置
    void restorePosition();
    bool findAndSnapToBestTarget(const QPoint&);
};
#endif
