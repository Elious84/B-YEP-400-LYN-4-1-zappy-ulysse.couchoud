/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** window
*/

#include "../inc/worker.hpp"

worker::BoardWidget::BoardWidget(int xsize, int ysize, std::shared_ptr<Game::Map> map, QWidget *parent) : QWidget(parent), _xSize(xsize), _ySize(ysize), _map(map)
{
    setFixedSize(1920, 1080);
    setWindowTitle("Board Widget");

    _map = map;
    show();
}

void worker::BoardWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);

    drawBoard(event, painter);
    drawSelectedTeam(event, painter);
}

void worker::BoardWidget::drawBoard(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int boardWidth = width() * 2 / 3;
    int squareSizeX = boardWidth / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);
    int offsetX = 0;
    int offsetY = 0;

    for (int row = 0; row < _ySize; ++row) {
        for (int col = 0; col < _xSize; ++col) {
            int x = offsetX + col * squareSize;
            int y = offsetY + row * squareSize;
            painter.drawRect(x, y, squareSize, squareSize);
        }
    }
}

void worker::BoardWidget::drawSelectedTeam(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int teamSideWidth = width() * 2 / 6;
    int teamSideHeight = height() / 2;
    int teamOffsetX = width() * 2 / 3;
    int teamOffsetY = 0;

    painter.drawRect(teamOffsetX, teamOffsetY, teamSideWidth, teamSideHeight);
}

// worker::MainWidget::MainWidget(QWidget *parent, int boardW, int boardH, std::shared_ptr<Game::Map> map)
    // : QWidget(parent)
// {
    // Widgets
    // _board = new BoardWidget(boardW, boardH, map);
    // _teamInfo = new TeamWidget();
    // _teamList = new TeamListWidget(teams);
    // _commands = new CommandWidget();
    // _resources = new ResourcesWidget();
// 
    // auto *rightLayout = new QVBoxLayout;
    // rightLayout->addWidget(_teamInfo, 2);  // ratio
    // rightLayout->addWidget(_teamList, 2);
    // 
    // auto *bottomRightLayout = new QHBoxLayout;
    // bottomRightLayout->addWidget(_commands, 1);
    // bottomRightLayout->addWidget(_resources, 1);
// 
    // rightLayout->addLayout(bottomRightLayout, 1);
// 
    // Global layout
    // auto *mainLayout = new QHBoxLayout(this);
    // mainLayout->addWidget(_board, 2);        // 2/3 pour la map
    // mainLayout->addLayout(rightLayout, 1);   // 1/3 pour le reste
// 
    // setLayout(mainLayout);
    // Connexion de la sélection
    // connect(_teamList, &TeamListWidget::teamSelected, _teamInfo, &TeamWidget::updateTeamInfo);
// }
// 
// worker::BoardWidget::BoardWidget(int xsize, int ysize, std::shared_ptr<Game::Map> map, QWidget *parent)
    // : QWidget(parent), _xSize(xsize), _ySize(ysize), _map(std::move(map))
// {
    // generateCells();
    // setMinimumSize(600, 600); // pour qu’il ait une taille raisonnable
// }
// 
// void worker::BoardWidget::generateCells()
// {
    // _cells.clear();
    // for (int y = 0; y < _ySize; ++y) {
        // for (int x = 0; x < _xSize; ++x) {
            // _cells.emplace_back(x, y); // Cell doit stocker ses coordonnées logiques
        // }
    // }
// }
// 
// QRect worker::BoardWidget::cellRect(int x, int y) const
// {
    // int boardWidth = width() * 2 / 3;
    // int squareSizeX = boardWidth / _xSize;
    // int squareSizeY = height() / _ySize;
    // int squareSize = qMin(squareSizeX, squareSizeY);
    // return QRect(x * squareSize, y * squareSize, squareSize, squareSize);
// }
// 
// void worker::BoardWidget::paintEvent(QPaintEvent *event)
// {
    // Q_UNUSED(event);
// 
    // QPainter painter(this);
    // painter.fillRect(rect(), Qt::black);
// 
    // painter.setPen(Qt::gray);
    // painter.setBrush(Qt::white);
// 
    // for (const auto &cell : _cells) {
        // QRect rect = cellRect(cell.x(), cell.y());
        // painter.drawRect(rect);
    // }
// }
// 
// void worker::BoardWidget::mousePressEvent(QMouseEvent *event)
// {
    // int cellWidth = width() / _xSize;
    // int cellHeight = height() / _ySize;
// 
    // int x = event->x() / cellWidth;
    // int y = event->y() / cellHeight;
// 
    // if (x >= 0 && x < _xSize && y >= 0 && y < _ySize) {
        // std::cout << "Clicked on cell (" << x << ", " << y << ")" << std::endl;
    // }
// }
// 
// worker::TeamWidget::TeamWidget(const std::vector<std::shared_ptr<Game::Team>> &teams, QWidget *parent)
    // : QWidget(parent), _teams(teams)
// {
    // auto *layout = new QVBoxLayout(this);
// 
    // _listWidget = new QListWidget(this);
    // _selectedLabel = new QLabel("No team selected", this);
// 
    // for (const auto &team : _teams) {
        // auto *item = new QListWidgetItem(team->getName(), _listWidget);
        // item->setData(Qt::UserRole, QVariant::fromValue(static_cast<void *>(team.get()))); // optionnel
    // }
    // connect(_listWidget, &QListWidget::itemClicked, this, &TeamWidget::onTeamSelected);
    // layout->addWidget(new QLabel("Liste des équipes :", this));
    // layout->addWidget(_listWidget);
    // layout->addWidget(_selectedLabel);
    // setLayout(layout);
// }
// 
// void worker::TeamWidget::onTeamSelected(QListWidgetItem *item)
// {
    // QString name = item->text();
    // _selectedLabel->setText("Équipe sélectionnée : " + name);
// 
    // for (const auto &team : _teams) {
        // if (team->getName() == name) {
            // emit teamSelected(team);  // Signal -> MainWidget
            // break;
        // }
    // }
// }
// 