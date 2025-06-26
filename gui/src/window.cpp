/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** window
*/

#include "../inc/worker.hpp"

worker::BoardWidget::BoardWidget(int xsize, int ysize, std::shared_ptr<Game::Map> map, QWidget *parent)
    : QWidget(parent), _xSize(xsize), _ySize(ysize), _map(map)
{
    setFixedSize(1920, 1080);
    setWindowTitle("Board Widget");
    show();
}

void worker::BoardWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);

    painter.fillRect(rect(), Qt::black);

    int boardWidth = width() * 2 / 3;
    int squareSizeX = boardWidth / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);
    int offsetX = 0;
    int offsetY = 0;

    // Style des cases
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);

    // Dessin du plateau
    for (int row = 0; row < _ySize; ++row) {
        for (int col = 0; col < _xSize; ++col) {
            int x = offsetX + col * squareSize;
            int y = offsetY + row * squareSize;
            painter.drawRect(x, y, squareSize, squareSize);
        }
    }
}
