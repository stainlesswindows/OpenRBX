#include "ColorSelector.h"

#include <G3D/Color3uint8.h>
#include <QApplication>
#include <QCursor>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QScrollBar>
#include <QStyleOption>
#include <QToolTip>
#include <QWheelEvent>

namespace {
constexpr int kColumns         = 8;
constexpr int kCellSize        = 32;
constexpr int kTopMargin       = 4;
constexpr int kBottomMargin    = 4;
constexpr int kLeftMargin      = 2;
constexpr int kRightMargin     = 2;
constexpr int kScrollBarWidth  = 14;
// How many rows are visible before a scrollbar appears.
// The widget still auto-shrinks to fit smaller palettes; this is just the cap.
constexpr int kMaxVisibleRows  = 8;
}

QColor brickColorToQColor(RBX::BrickColor color)
{
	G3D::Color3uint8 rgb = color.color3uint8();
	return QColor(rgb.r, rgb.g, rgb.b);
}

ColorSelector::ColorSelector(QWidget* parent)
	: QWidget(parent)
	, m_color(RBX::BrickColor::colorPalette().front())
	, m_hot(-1)
	, m_pressed(-1)
	, m_scrollOffset(0)
{
	setMouseTracking(true);

	m_scrollBar = new QScrollBar(Qt::Vertical, this);
	m_scrollBar->hide();
	connect(m_scrollBar, &QScrollBar::valueChanged, this, [this](int v) {
		m_scrollOffset = v;
		// Re-evaluate hover under the cursor since rows moved.
		if (underMouse()) {
			int hit = hitTest(mapFromGlobal(QCursor::pos()));
			m_hot = hit;
		}
		update();
	});

	updateScrollBar();
}

int ColorSelector::rowCount() const
{
	int count = static_cast<int>(RBX::BrickColor::colorPalette().size());
	return (count + kColumns - 1) / kColumns;
}

int ColorSelector::contentHeight() const
{
	return kTopMargin + rowCount() * kCellSize + kBottomMargin;
}

QSize ColorSelector::sizeHint() const
{
	int visibleRows = qMin(rowCount(), kMaxVisibleRows);
	int h = kTopMargin + visibleRows * kCellSize + kBottomMargin;
	int w = kLeftMargin + kColumns * kCellSize + kRightMargin;
	if (rowCount() > kMaxVisibleRows) {
		w += kScrollBarWidth;
	}
	return QSize(w, h);
}

QSize ColorSelector::minimumSizeHint() const
{
	int h = kTopMargin + kCellSize + kBottomMargin;
	int w = kLeftMargin + kColumns * kCellSize + kRightMargin;
	return QSize(w, h);
}

void ColorSelector::updateScrollBar()
{
	if (width() <= 0 || height() <= 0) {
		m_scrollBar->hide();
		return;
	}

	int contentH = contentHeight();
	int viewportH = height();

	if (contentH > viewportH) {
		int sbX = width() - kScrollBarWidth - 1;
		m_scrollBar->setGeometry(sbX, 1, kScrollBarWidth, viewportH - 2);
		m_scrollBar->setRange(0, contentH - viewportH);
		m_scrollBar->setPageStep(viewportH);
		m_scrollBar->setSingleStep(kCellSize);
		m_scrollBar->show();
	} else {
		m_scrollBar->hide();
		if (m_scrollOffset != 0) {
			m_scrollOffset = 0;
			m_scrollBar->setValue(0);
			update();
		}
		m_scrollBar->setRange(0, 0);
	}
}

void ColorSelector::resizeEvent(QResizeEvent* event)
{
	QWidget::resizeEvent(event);
	updateScrollBar();
}

void ColorSelector::wheelEvent(QWheelEvent* event)
{
	if (m_scrollBar->isVisible()) {
		QApplication::sendEvent(m_scrollBar, event);
		event->accept();
	} else {
		QWidget::wheelEvent(event);
	}
}

void ColorSelector::setColor(RBX::BrickColor color)
{
	m_color = color;
	update();
}

QRect ColorSelector::cellRect(int index) const
{
	int x = index % kColumns;
	int y = index / kColumns;
	return QRect(kLeftMargin + x * kCellSize,
				 kTopMargin + y * kCellSize - m_scrollOffset,
				 kCellSize, kCellSize);
}

int ColorSelector::hitTest(QPoint point) const
{
	int count = static_cast<int>(RBX::BrickColor::colorPalette().size());
	for (int i = 0; i < count; i++) {
		if (cellRect(i).contains(point)) {
			return i;
		}
	}
	return -1;
}

void ColorSelector::paintEvent(QPaintEvent* /*event*/)
{
	QPainter painter(this);
	const RBX::BrickColor::Colors& colors = RBX::BrickColor::colorPalette();

	for (int i = 0; i < static_cast<int>(colors.size()); i++) {
		QRect cell = cellRect(i);
		// Skip cells fully outside the viewport (helps a lot when the
		// palette is large and only a few rows are visible).
		if (cell.bottom() < 0 || cell.top() > height()) {
			continue;
		}
		bool selected = colors[i] == m_color;

		if (i == m_hot || selected) {
			QStyleOptionToolButton option;
			option.initFrom(this);
			option.styleObject = nullptr;
			option.rect = cell;
			option.state = QStyle::State_Enabled | QStyle::State_AutoRaise;
			if (i == m_hot) {
				option.state |= QStyle::State_MouseOver | QStyle::State_Raised;
			}
			if (i == m_pressed) {
				option.state |= QStyle::State_Sunken;
			}
			if (selected) {
				option.state |= QStyle::State_On;
			}
			style()->drawPrimitive(QStyle::PE_PanelButtonTool, &option, &painter, this);
		}

		cell.adjust(3, 3, -3, -3);
		painter.fillRect(cell, brickColorToQColor(colors[i]));
		painter.setPen(palette().color(QPalette::Dark));
		painter.drawRect(cell.adjusted(0, 0, -1, -1));
	}
}

bool ColorSelector::event(QEvent* event)
{
	if (event->type() == QEvent::ToolTip) {
		QHelpEvent* help = static_cast<QHelpEvent*>(event);
		int hit = hitTest(help->pos());
		if (hit >= 0) {
			QToolTip::showText(help->globalPos(), RBX::BrickColor::colorPalette()[hit].name().c_str(), this);
		}
		else {
			QToolTip::hideText();
		}
		return true;
	}
	return QWidget::event(event);
}

void ColorSelector::mouseMoveEvent(QMouseEvent* event)
{
	int hit = hitTest(event->position().toPoint());
	if (hit != m_hot) {
		m_hot = hit;
		update();
	}
}

void ColorSelector::mousePressEvent(QMouseEvent* event)
{
	m_pressed = hitTest(event->position().toPoint());
	update();
}

void ColorSelector::mouseReleaseEvent(QMouseEvent* event)
{
	int hit = hitTest(event->position().toPoint());
	m_pressed = -1;
	if (hit == -1) {
		update();
		return;
	}

	m_color = RBX::BrickColor::colorPalette()[hit];
	update();
	if (m_colorSelected) {
		m_colorSelected(m_color);
	}
}

void ColorSelector::leaveEvent(QEvent* /*event*/)
{
	m_hot = -1;
	update();
}