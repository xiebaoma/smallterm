#include "JigsawPieceWidget.h"
#include <QMouseEvent>
#include <QApplication>
#include <QDebug>

JigsawPieceWidget::JigsawPieceWidget(QWidget* parent)
    : QLabel(parent),
    m_dragging(false),
    m_targetLabel(nullptr),
    m_snapEnabled(true),
    m_isSnapped(false),
    isCorrect(false)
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

    // 移动到目标Label的位置
    move(m_targetLabel->pos());
    m_isSnapped = true;

    // 改变样式表示已吸附
    setStyleSheet("background-color: lightgreen; border: 1px solid black;");
}

void JigsawPieceWidget::restorePosition()
{
    move(m_originalPosition);
    m_isSnapped = false;

    // 恢复原始样式
    setStyleSheet("");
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
        if (m_snapEnabled && !findAndSnapToBestTarget(event->globalPos())) {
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

    foreach (QLabel* target, potentialTargets) {
        // 检查Label名称是否以"Location"开头
        if (target->objectName().startsWith("Location")) {
            QPoint targetPos = target->mapFromGlobal(globalPos);
            if (target->rect().contains(targetPos)) {
                setTargetLabel(target);
                //检查位置是否正确
                if(m_correctLabel==m_targetLabel){
                    isCorrect=true;
                    emit correct();
                }
                else    isCorrect=false;
                snapToTarget();
                return true;
            }
        }
    }

    return false;
}

