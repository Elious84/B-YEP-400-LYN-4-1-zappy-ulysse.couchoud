/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** window
*/

#include "../inc/worker.hpp"

worker::BoardWidget::BoardWidget(int xsize, int ysize, QWidget *parent)
    : QWidget(parent), _xSize(xsize), _ySize(ysize)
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

    // Calcul de la taille d'une case
    int squareSize = qMin(width() / _xSize, height() / _ySize);

    // Alignement à gauche
    int offsetX = 0;
    int offsetY = (height() - (_ySize * squareSize)) / 2;  // Centrage vertical

    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);

    for (int row = 0; row < _ySize; ++row) {
        for (int col = 0; col < _xSize; ++col) {
            int x = offsetX + col * squareSize;
            int y = offsetY + row * squareSize;
            painter.drawRect(x, y, squareSize, squareSize);
        }
    }
}
