#include "jigsawpiecewidget.h"
#include <QMouseEvent>
#include <QApplication>
#include <QDebug>
#include <QPainter>
#include <QPolygon>
#include <QBitmap>
#include <QPaintEvent>
#include <QRegularExpression>
#include <climits>
// TriangleTargetLabel 实现
TriangleTargetLabel::TriangleTargetLabel(int triangleType, QWidget* parent)
    : QLabel(parent), m_triangleType(triangleType)
{
    setFrameStyle(QFrame::NoFrame);
    setAlignment(Qt::AlignCenter);
    // 设置透明背景，让自定义绘制的三角形显示
    setStyleSheet("background-color: transparent;");
}

void TriangleTargetLabel::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    int size = qMin(width(), height());
    int centerX = size / 2;
    int centerY = size / 2;
    
    // 绘制三角形背景
    QPolygon triangle;
    switch (m_triangleType) {
        case 0: // 上三角形：从中心到上边
            triangle << QPoint(0, 0) << QPoint(size, 0) << QPoint(centerX, centerY);
            break;
        case 1: // 右三角形：从中心到右边
            triangle << QPoint(size, 0) << QPoint(size, size) << QPoint(centerX, centerY);
            break;
        case 2: // 下三角形：从中心到下边
            triangle << QPoint(size, size) << QPoint(0, size) << QPoint(centerX, centerY);
            break;
        case 3: // 左三角形：从中心到左边
            triangle << QPoint(0, size) << QPoint(0, 0) << QPoint(centerX, centerY);
            break;
    }
    
    // 填充三角形背景
    painter.setBrush(QBrush(QColor(240, 240, 240, 120)));
    painter.setPen(QPen(QColor(100, 100, 100, 180), 2));
    painter.drawPolygon(triangle);
    
    // 绘制虚线边框
    QPen dashedPen(QColor(150, 150, 150, 200), 2, Qt::DashLine);
    painter.setPen(dashedPen);
    painter.drawPolygon(triangle);
}

JigsawPieceWidget::JigsawPieceWidget(QWidget* parent)
    : QLabel(parent),
    m_dragging(false),
    m_targetLabel(nullptr),
    m_snapEnabled(true),
    m_isSnapped(false),
    isCorrect(false),
    m_triangleType(-1)

{
    setMouseTracking(true);
    setFrameStyle(QFrame::Box);
    setAlignment(Qt::AlignCenter);
}

JigsawPieceWidget::~JigsawPieceWidget()
{
}

void JigsawPieceWidget::setTargetLabel(QLabel* targetLabel)
{
    m_targetLabel = targetLabel;
}

void JigsawPieceWidget::setSnapEnabled(bool enabled)
{
    m_snapEnabled = enabled;
}

bool JigsawPieceWidget::isSnapped() const
{
    return m_isSnapped;
}

bool JigsawPieceWidget::isInTargetArea(const QPoint& pos) const
{
    if (!m_targetLabel || !m_snapEnabled)
        return false;

    // 将全局坐标转换为目标Label的局部坐标
    QPoint targetPos = m_targetLabel->mapFromGlobal(pos);

    // 检查是否在目标Label的矩形区域内
    return m_targetLabel->rect().contains(targetPos);
}

void JigsawPieceWidget::snapToTarget()
{
    if (!m_targetLabel)
        return;

    // 保存原始位置
    m_originalPosition = pos();

    // 计算正确的吸附位置 - 直接对齐到目标标签的位置
    // 让拼图块完全覆盖目标标签
    QRect targetGeometry = m_targetLabel->geometry();
    QPoint targetPosition = targetGeometry.topLeft();
    
    qDebug() << "=== 吸附调试信息 ===";
    qDebug() << "  目标标签几何:" << targetGeometry;
    qDebug() << "  目标位置:" << targetPosition;
    qDebug() << "  拼图块大小:" << size();
    qDebug() << "  当前拼图块位置:" << pos();
    qDebug() << "  将移动到位置:" << targetPosition;
    
    // 移动到目标位置
    move(targetPosition);
    m_isSnapped = true;
    
    // 验证吸附后的位置
    QPoint actualPosition = pos();
    qDebug() << "  吸附后实际位置:" << actualPosition;
    qDebug() << "  位置差距:" << QPoint(actualPosition - targetPosition).manhattanLength();

    // 改变样式表示已吸附 - 保持完全透明背景，就像3x3拼图那样
    setStyleSheet("background-color: transparent;");
    
    // 触发重绘
    update();
}

void JigsawPieceWidget::restorePosition()
{
    move(m_originalPosition);
    m_isSnapped = false;
    
    // 重置正确性状态，因为拼图块已经被移动
    isCorrect = false;

    // 恢复原始样式 - 保持透明背景
    setStyleSheet("background-color: transparent;");
    
    // 触发重绘以移除吸附状态的高亮边框
    update();
}

void JigsawPieceWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_dragStartPosition = event->pos();
        m_dragging = true;

        // 保存当前位置
        m_originalPosition = pos();

        // 如果之前已吸附，先恢复位置
        if (m_isSnapped) {
            restorePosition();

        } else {
            // 即使没有吸附，开始拖拽时也应该重置正确性状态
            isCorrect = false;
        }

        // 提升到顶层
        raise();
    }

    QLabel::mousePressEvent(event);
}

void JigsawPieceWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton))
    {
        QPoint offset = event->pos() - m_dragStartPosition;
        move(pos() + offset);
    }

    QLabel::mouseMoveEvent(event);
}

void JigsawPieceWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_dragging = false;

        // 尝试吸附到任何合适的目标

        if (m_snapEnabled && !findAndSnapToBestTarget(event->globalPosition().toPoint())) {
            // 如果没有找到合适的目标，恢复位置
            //restorePosition();
        }
    }

    QLabel::mouseReleaseEvent(event);
}
bool JigsawPieceWidget::findAndSnapToBestTarget(const QPoint& globalPos)
{
    if (!parentWidget())
        return false;

    // 查找所有可能是目标的QLabel
    QList<QLabel*> potentialTargets = parentWidget()->findChildren<QLabel*>();
    // 计算拼图块的中心点在父容器坐标系中的位置
    QRect pieceGeometry = geometry();
    QPoint pieceCenterLocal = pieceGeometry.center();
    
    QLabel* bestTarget = nullptr;
    int minDistance = INT_MAX;

    qDebug() << "=== 寻找最佳目标 ===";
    qDebug() << "拼图块几何:" << pieceGeometry << "中心:" << pieceCenterLocal;

    // 首先检查是否可以匹配到正确的目标标签
    if (m_correctLabel) {
        QRect correctGeometry = m_correctLabel->geometry();
        QPoint correctCenterLocal = correctGeometry.center();
        int correctDistance = QPoint(pieceCenterLocal - correctCenterLocal).manhattanLength();
        
        qDebug() << "检查正确目标:" << m_correctLabel->objectName() 
                 << "几何:" << correctGeometry
                 << "中心:" << correctCenterLocal 
                 << "距离:" << correctDistance;
        
        // 如果拼图块距离正确目标足够近，直接选择正确目标
        if (correctDistance < 60) {
            bestTarget = m_correctLabel;
            minDistance = correctDistance;
            qDebug() << "直接选择正确目标:" << bestTarget->objectName() << "距离:" << minDistance;
        }
    }
    
    // 如果没有找到正确目标或距离太远，再寻找其他目标
    if (!bestTarget) {
        foreach (QLabel* target, potentialTargets) {
            // 检查Label名称是否完全匹配Location1-Location25的模式
            QString targetName = target->objectName();
            QRegularExpression locationPattern("^Location([1-9]|1[0-9]|2[0-5])$");
            
            if (locationPattern.match(targetName).hasMatch()) {
                // 计算目标标签的中心点（在同一父容器坐标系中）
                QRect targetGeometry = target->geometry();
                QPoint targetCenterLocal = targetGeometry.center();
                
                // 计算拼图块中心与目标中心的距离
                int distance = QPoint(pieceCenterLocal - targetCenterLocal).manhattanLength();
                
                qDebug() << "检测目标:" << targetName 
                         << "几何:" << targetGeometry
                         << "中心:" << targetCenterLocal 
                         << "距离:" << distance;
                
                // 找到最近的目标，使用更严格的阈值
                if (distance < minDistance && distance < 60) { // 适当增加阈值
                    minDistance = distance;
                    bestTarget = target;
                }
            }
        }
        qDebug() << "备选目标选择:" << (bestTarget ? bestTarget->objectName() : "null") << "距离:" << minDistance;
    }
    
    if (bestTarget) {
        qDebug() << "选择最佳目标:" << bestTarget->objectName() << "距离:" << minDistance;
        setTargetLabel(bestTarget);
        //检查位置是否正确
        qDebug() << "检查拼图块正确性:";
        qDebug() << "  正确目标:" << (m_correctLabel ? m_correctLabel->objectName() : "null");
        qDebug() << "  当前目标:" << (m_targetLabel ? m_targetLabel->objectName() : "null");
        qDebug() << "  是否匹配:" << (m_correctLabel == m_targetLabel);
        
        if(m_correctLabel==m_targetLabel){
            isCorrect=true;
            qDebug() << "拼图块放置正确！发射correct信号";
            emit correct();
        }
        else {
            isCorrect=false;
            qDebug() << "拼图块放置错误！";
        }
        snapToTarget();
        return true;
    }

    return false;
}

// 设置三角形遮罩
void JigsawPieceWidget::setTriangleMask(int triangleType)
{
    // 保存三角形类型
    m_triangleType = triangleType;
    
    int width = this->width();
    int height = this->height();
    
    // 创建遮罩
    QBitmap mask(width, height);
    mask.clear();
    
    QPainter painter(&mask);
    painter.setBrush(Qt::color1);
    painter.setPen(Qt::color1);
    
    // 根据三角形类型创建三角形路径
    QPolygon triangle;
    int centerX = width / 2;
    int centerY = height / 2;
    
    switch (triangleType) {
        case 0: // 上三角形：从中心到上边的三角形
            triangle << QPoint(0, 0) << QPoint(width, 0) << QPoint(centerX, centerY);
            break;
        case 1: // 右三角形：从中心到右边的三角形
            triangle << QPoint(width, 0) << QPoint(width, height) << QPoint(centerX, centerY);
            break;
        case 2: // 下三角形：从中心到下边的三角形
            triangle << QPoint(width, height) << QPoint(0, height) << QPoint(centerX, centerY);
            break;
        case 3: // 左三角形：从中心到左边的三角形
            triangle << QPoint(0, height) << QPoint(0, 0) << QPoint(centerX, centerY);
            break;
        default:
            // 如果不是三角形类型，不设置遮罩
            return;
    }
    
    painter.drawPolygon(triangle);
    painter.end();
    
    // 应用遮罩到widget
    setMask(mask);
}

// 重写paintEvent来绘制三角形边框
void JigsawPieceWidget::paintEvent(QPaintEvent* event)
{
    // 先调用父类的paintEvent来绘制图片内容
    QLabel::paintEvent(event);
    
    // 如果有三角形类型，绘制边框
    if (m_triangleType >= 0 && m_triangleType <= 3) {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        
        // 设置画笔 - 细黑色边框，宽度1像素，更加简洁
        QPen pen(Qt::black, 1, Qt::SolidLine);
        painter.setPen(pen);
        
        int width = this->width();
        int height = this->height();
        int centerX = width / 2;
        int centerY = height / 2;
        
        // 根据三角形类型绘制边框线条
        switch (m_triangleType) {
            case 0: // 上三角形：从中心到上边的三角形
                painter.drawLine(0, 0, width, 0);               // 上边
                painter.drawLine(0, 0, centerX, centerY);       // 左边到中心
                painter.drawLine(width, 0, centerX, centerY);   // 右边到中心
                break;
            case 1: // 右三角形：从中心到右边的三角形
                painter.drawLine(width, 0, width, height);      // 右边
                painter.drawLine(width, 0, centerX, centerY);   // 上边到中心
                painter.drawLine(width, height, centerX, centerY); // 下边到中心
                break;
            case 2: // 下三角形：从中心到下边的三角形
                painter.drawLine(0, height, width, height);     // 下边
                painter.drawLine(width, height, centerX, centerY); // 右边到中心
                painter.drawLine(0, height, centerX, centerY);  // 左边到中心
                break;
            case 3: // 左三角形：从中心到左边的三角形
                painter.drawLine(0, 0, 0, height);              // 左边
                painter.drawLine(0, height, centerX, centerY);  // 下边到中心
                painter.drawLine(0, 0, centerX, centerY);       // 上边到中心
                break;
        }
        
        // 如果已吸附，不绘制额外的边框，保持简洁，就像3x3拼图那样
        // 只有在需要调试时才显示边框
        if (m_isSnapped && false) { // 暂时禁用高亮边框
            QPen highlightPen(Qt::green, 1, Qt::SolidLine);
            painter.setPen(highlightPen);
            
            switch (m_triangleType) {
                case 0: // 上三角形：从中心到上边的三角形
                    painter.drawLine(0, 0, width, 0);
                    painter.drawLine(0, 0, centerX, centerY);
                    painter.drawLine(width, 0, centerX, centerY);
                    break;
                case 1: // 右三角形：从中心到右边的三角形
                    painter.drawLine(width, 0, width, height);
                    painter.drawLine(width, 0, centerX, centerY);
                    painter.drawLine(width, height, centerX, centerY);
                    break;
                case 2: // 下三角形：从中心到下边的三角形
                    painter.drawLine(0, height, width, height);
                    painter.drawLine(width, height, centerX, centerY);
                    painter.drawLine(0, height, centerX, centerY);
                    break;
                case 3: // 左三角形：从中心到左边的三角形
                    painter.drawLine(0, 0, 0, height);
                    painter.drawLine(0, height, centerX, centerY);
                    painter.drawLine(0, 0, centerX, centerY);
                    break;
            }
        }
    }
}
