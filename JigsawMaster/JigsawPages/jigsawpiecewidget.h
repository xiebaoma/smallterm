#ifndef JIGSAWPIECEWIDGET_H
#define JIGSAWPIECEWIDGET_H

#include <QLabel>
#include <QMouseEvent>
#include <QWidget>
#include <QPainter>
#include <QPolygon>

// 三角形目标区域类
class TriangleTargetLabel : public QLabel
{
    Q_OBJECT
public:
    explicit TriangleTargetLabel(int triangleType, QWidget* parent = nullptr);
    void setTriangleType(int type) { m_triangleType = type; update(); }
    int getTriangleType() const { return m_triangleType; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_triangleType; // 0-3: 上、右、下、左三角形
};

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

    
    // 设置三角形遮罩
    void setTriangleMask(int triangleType);
    
    // 获取三角形类型
    int getTriangleType() const { return m_triangleType; }
    QLabel* m_correctLabel;   //正确的label
    bool isCorrect;           //是否归位的bool变量
    
    // 获取是否正在拖拽
    bool isDragging() const { return m_dragging; }
signals:
    void correct();
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    QPoint m_dragStartPosition;
    bool m_dragging;
    QLabel* m_targetLabel;    // 目标Label
    bool m_snapEnabled;       // 是否启用吸附
    bool m_isSnapped;         // 是否已吸附
    QPoint m_originalPosition; // 原始位置
    int m_triangleType;       // 三角形类型 (0-3)
    // 检查是否在目标Label区域内
    bool isInTargetArea(const QPoint& pos) const;
    // 吸附到目标Label
    void snapToTarget();
    // 恢复到原始位置
    void restorePosition();
    bool findAndSnapToBestTarget(const QPoint&);
};
#endif
