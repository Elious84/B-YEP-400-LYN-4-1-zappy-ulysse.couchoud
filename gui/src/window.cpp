/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** window
*/

#include "../inc/worker.hpp"

worker::BoardWidget::BoardWidget(int size, QWidget *parent)
    : QWidget(parent), _boardSize(size)
{
    setFixedSize(400, 400);
    setWindowTitle("Board Widget");
    
    // Show the window when constructed
    show();
    
    // Optional: Raise the window to front
    // raise();
    // activateWindow();
}

void worker::BoardWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    std::cout << "Paint event laucnched" << std::endl;

    QPainter painter(this);
    
    // Fill background with black
    painter.fillRect(rect(), Qt::black);
    
    // Calculate square size based on widget size
    int squareSize = qMin(width(), height()) / _boardSize;
    
    // Calculate offset to center the board
    int offsetX = (width() - (_boardSize * squareSize)) / 2;
    int offsetY = (height() - (_boardSize * squareSize)) / 2;
    
    // Draw white squares
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);  // Black border around squares
    
    for (int row = 0; row < _boardSize; ++row) {
        for (int col = 0; col < _boardSize; ++col) {
            int x = offsetX + col * squareSize;
            int y = offsetY + row * squareSize;
            painter.drawRect(x, y, squareSize, squareSize);
        }
    }
}
