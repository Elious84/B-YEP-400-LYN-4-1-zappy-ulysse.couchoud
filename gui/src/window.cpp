/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** window
*/

#include "../inc/worker.hpp"

worker::BoardWidget::BoardWidget(int xsize, int ysize, std::shared_ptr<Game::Map> map, std::vector<std::shared_ptr<Game::Team>> teams, std::vector<std::shared_ptr<Game::Player>> players, QStringList messages, QWidget *parent)
    : QWidget(parent), _xSize(xsize), _ySize(ysize), _map(map), _teams(teams), _players(players), _messages(messages)
{
    setFixedSize(1600, 900);
    setWindowTitle("Board Widget");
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
    drawTeams(event, painter);
    drawMessages(event, painter);
    drawRessources(event, painter);
    drawPlayers(event, painter);
    drawCircles(event, painter);
    drawSquares(event, painter);
}

void worker::BoardWidget::drawPlayers(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int boardWidth = width() * 2 / 3;
    int squareSizeX = boardWidth / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);

    // QFont font("Arial", 8, QFont::Bold);
    // painter.setFont(font);
    // QFontMetrics metrics(font);

    for (const auto &player : _players) {
        if (!player->isAlive())
            continue;
        int col = player->getX();
        int row = player->getY();
        int x = col * squareSize;
        int y = row * squareSize;

        int teamId = player->getTeamId();
        QColor color;
        switch (teamId % 6) {
            case 0: color = Qt::red; break;
            case 1: color = Qt::blue; break;
            case 2: color = Qt::green; break;
            case 3: color = Qt::yellow; break;
            case 4: color = Qt::magenta; break;
            case 5: color = Qt::cyan; break;
        }

        painter.setBrush(color);
        painter.setPen(Qt::black);

        // Centre du cercle dans la case
        int cx = x + squareSize / 2;
        int cy = y + squareSize / 2;
        int radius = squareSize / 3;

        painter.drawEllipse(QPoint(cx, cy), radius, radius);
        Game::Direction orientation = player->getOrientation();
        QPolygon triangle;
        int arrowSize = radius / 2;
        switch (orientation) {
            case Game::Direction::NORTH:
                triangle << QPoint(cx, cy - radius + 2)
                        << QPoint(cx + arrowSize, cy)
                        << QPoint(cx - arrowSize, cy);
                break;
            case Game::Direction::EAST:
                triangle << QPoint(cx + radius - 2, cy)
                        << QPoint(cx, cy - arrowSize)
                        << QPoint(cx, cy + arrowSize);
                break;
            case Game::Direction::SOUTH:
                triangle << QPoint(cx, cy + radius - 2)
                        << QPoint(cx - arrowSize, cy)
                        << QPoint(cx + arrowSize, cy);
                break;
            case Game::Direction::WEST:
                triangle << QPoint(cx - radius + 2, cy)
                        << QPoint(cx, cy - arrowSize)
                        << QPoint(cx, cy + arrowSize);
                break;
        }
        painter.setBrush(Qt::black);
        painter.drawPolygon(triangle);
    }
}

void worker::BoardWidget::drawBoard(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int boardSize = _xSize * _ySize;
    int squareSizeX = (width() * 2 / 3) / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);
    _boardWidth = squareSize * _xSize;
    int offsetX = 0;
    int offsetY = 0;
    QFont font("Arial", 4);
    painter.setFont(font);
    QFontMetrics metrics(font);
    int lineHeight = metrics.height();
    int x2 = 0;
    int y2 = 0;
    std::vector<Game::Tiles> tiles = _map->getTiles();
    int c = 0;

    for (int row = 0; row < _ySize; ++row) {
        for (int col = 0; col < _xSize; ++col) {
            int x = offsetX + col * squareSize;
            int y = offsetY + row * squareSize;
            QRect cell(x, y, squareSize, squareSize);
            painter.drawRect(cell);
            x2 = cell.left() + 2;
            y2 = cell.top() + lineHeight;

            for (int i = 0; i < 7; i++) {
                QStringList lines = {
                    QString::number(tiles[c].getFood()),
                    QString::number(tiles[c].getLinemate()),
                    QString::number(tiles[c].getDeraumere()),
                    QString::number(tiles[c].getSibur()),
                    QString::number(tiles[c].getMendiane()),
                    QString::number(tiles[c].getPhiras()),
                    QString::number(tiles[c].getThystame())
                };
                QFontMetrics metrics(painter.font());
                int lineHeight = metrics.height();
                int yOffset = 0;
                for (const QString &line : lines) {
                    painter.drawText(x2, y2 + yOffset, line);
                    yOffset += lineHeight;
                }
            }
            if (c <= boardSize) c++;
            else c = 0;
        }
    }
}

void worker::BoardWidget::printPlayer(std::shared_ptr<Game::Player> player, int x, int y, QPainter &painter)
{
    QString infoLine = 
        "ID:" + QString::number(player->getId()) +
        " | Level:" + QString::number(player->getLevel()) +
        " | Pos:" + QString::number(player->getX()) + "," + QString::number(player->getY()) +
        " | Food:" + QString::number(player->getFood()) +
        " | Linemate:" + QString::number(player->getLinemate()) +
        " | Deraumere:" + QString::number(player->getDeraumere()) +
        " | Sibur:" + QString::number(player->getSibur()) +
        " | Mendiane:" + QString::number(player->getMendiane()) +
        " | Phiras:" + QString::number(player->getPhiras()) +
        " | Thystame:" + QString::number(player->getThystame());

    painter.drawText(x, y, infoLine);
}

void worker::BoardWidget::printDeadPlayer(std::shared_ptr<Game::Player> player, int x, int y, QPainter &painter)
{
    QString infoLine = 
        "ID:" + QString::number(player->getId()) +
        " | Level:" + QString::number(player->getLevel()) +
        " | Pos:" + QString::number(player->getX()) + "," + QString::number(player->getY()) +
        " | Food:" + QString::number(player->getFood()) +
        " | Linemate:" + QString::number(player->getLinemate()) +
        " | Deraumere:" + QString::number(player->getDeraumere()) +
        " | Sibur:" + QString::number(player->getSibur()) +
        " | Mendiane:" + QString::number(player->getMendiane()) +
        " | Phiras:" + QString::number(player->getPhiras()) +
        " | Thystame:" + QString::number(player->getThystame());

    painter.setPen(Qt::red);
    painter.drawText(x, y, infoLine);
    painter.setPen(Qt::black);
}

void worker::BoardWidget::drawSelectedTeam(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int teamSideWidth = width() - _boardWidth;
    int teamSideHeight = height() * 2 / 3;
    int teamOffsetX = _boardWidth;
    int teamOffsetY = 0;

    QRect area(teamOffsetX, teamOffsetY, teamSideWidth, teamSideHeight);
    painter.drawRect(area);
    if (!_selectedTeam)
        return;
    QFont font("Arial", 8);
    painter.setFont(font);
    QFontMetrics metrics(font);
    int lineHeight = metrics.height();
    int x = area.left() + 5;
    int y = area.top() + lineHeight;
    for (const auto &player : _players) {
        if (!player)
            continue;
        if (!_selectedTeam || player->getTeamId() != _selectedTeam->getId())
            continue;
        if (y > area.bottom())
            break;
        if (player->isAlive())
            printPlayer(player, x, y, painter);
        else
            printDeadPlayer(player, x, y, painter);
        y += lineHeight;
    }
}

void worker::BoardWidget::drawTeams(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    int teamsSideWidth = width() - _boardWidth;
    int teamsSideHeight = height() / 3;
    int teamsOffsetX = _boardWidth;;
    int teamsOffsetY = height() / 3;

    QRect area(teamsOffsetX, teamsOffsetY, teamsSideWidth, teamsSideHeight);
    painter.drawRect(area);
}

void worker::BoardWidget::drawMessages(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);

    int teamsSideWidth = (width() - _boardWidth) / 2;
    int teamsSideHeight = height() / 3;
    int teamsOffsetX = _boardWidth;;
    int teamsOffsetY = height() * 2 / 3;
    QRect area(teamsOffsetX, teamsOffsetY, teamsSideWidth, teamsSideHeight);
    painter.drawRect(area);

    QFont font("Arial", 12);
    painter.setFont(font);
    QFontMetrics metrics(font);
    int lineHeight = metrics.height();
    int x = area.left() + 5;
    int y = area.top() + lineHeight;
    for (const QString &line : _messages) {
        painter.drawText(x, y, line);
        y += lineHeight;
    }
}

void worker::BoardWidget::drawRessources(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);

    int resSideWidth = (width() - _boardWidth) / 2;
    int resSideHeight = height() / 3;
    int resOffsetX = _boardWidth + resSideWidth;
    int resOffsetY = height() * 2 / 3;
    QRect area(resOffsetX, resOffsetY, resSideWidth, resSideHeight);
    painter.drawRect(area);
    QFont font("Arial", 12);
    painter.setFont(font);
    QFontMetrics metrics(painter.font());
    int lineHeight = metrics.height();
    int yOffset = 0;
    int x = area.left() + 2;
    int y = area.top() + lineHeight;

    QStringList lines = {
        "Food: " + QString::number(_map->getTotalFood()),
        "Linemate: " + QString::number(_map->getTotalLinemate()),
        "Deraumere: " + QString::number(_map->getTotalDeraumere()),
        "Sibur: " + QString::number(_map->getTotalSibur()),
        "Mendiane: " + QString::number(_map->getTotalMendiane()),
        "Phiras: " + QString::number(_map->getTotalPhiras()),
        "Thystame: " + QString::number(_map->getTotalThystame())
    };
    for (const QString &line : lines) {
        painter.drawText(x, y + yOffset, line);
        yOffset += lineHeight;
    }
}

void worker::BoardWidget::addMessage(QString message)
{
    _messages.append(message);

    int teamsSideHeight = height() / 3;
    QFont font("Arial", 12);
    QFontMetrics metrics(font);
    int lineHeight = metrics.height();

    int maxLines = teamsSideHeight / lineHeight;
    while (_messages.size() > maxLines) {
        _messages.pop_front();
    }
    update();
}

void worker::BoardWidget::addPlayer(std::shared_ptr<Game::Player> player)
{
    _players.push_back(player);
    update();
}

void worker::BoardWidget::setTeams(std::vector<std::shared_ptr<Game::Team>> teams)
{
    _teams = std::move(teams);
    // Nettoyage
    for (QPushButton *button : _clickTeamsList) {
        button->deleteLater();
    }
    _clickTeamsList.clear();

    // même que drawTeams
    int teamsSideWidth = width() - _boardWidth;
    int teamsSideHeight = height() / 3;
    int teamsOffsetX = _boardWidth;;
    int teamsOffsetY = height() / 3;
    QRect area(teamsOffsetX, teamsOffsetY, teamsSideWidth, teamsSideHeight);

    int buttonHeight = 30;
    int spacing = 5;
    int y = area.top() + spacing;

    for (const auto &team : _teams) {
        QPushButton *button = new QPushButton(team->getName(), this);
        button->setGeometry(area.left() + spacing, y, area.width() - 2 * spacing, buttonHeight);
        button->show();
        _clickTeamsList.push_back(button);

        connect(button, &QPushButton::clicked, this, [this, team]() {
            _selectedTeam = team;
            QTimer::singleShot(0, this, [this]() {
                this->update();
            }); // Redessiner pour refléter le changement, par exemple dans drawSelectedTeam
        });

        y += buttonHeight + spacing;
    }
    this->update();
}

void worker::BoardWidget::addCircle(int x, int y)
{
    circle c;
    int squareSizeX = _boardWidth / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);
    int col = x * squareSize;
    int row = y * squareSize;
    c.x = col + squareSize / 2;
    c.y = row + squareSize / 2;
    c.radius = qMin((_boardWidth / _xSize), (height() / _ySize)) / 2;
    _circles.push_back(c);
    update();
}

void worker::BoardWidget::addSquares(int x, int y)
{
    square s;
    int squareSizeX = _boardWidth / _xSize;
    int squareSizeY = height() / _ySize;
    int squareSize = qMin(squareSizeX, squareSizeY);

    int col = x * squareSize;
    int row = y * squareSize;

    s.x = col;
    s.y = row;
    s.X = x;
    s.Y = y;
    s.size = squareSize;

    _squares.push_back(s);
    update();
}

void worker::BoardWidget::drawCircles(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    painter.setPen(Qt::green);
    painter.setBrush(Qt::NoBrush);

    for (std::size_t i = 0; i < _circles.size(); ) {
        auto &c = _circles[i];
        c.radius *= 1.2;
        if (c.radius > qMin((_boardWidth / _xSize), (height() / _ySize)) * 5) {
            _circles.erase(_circles.begin() + i);
            continue;
        }
        painter.drawEllipse(QPoint(c.x, c.y), c.radius, c.radius);
        ++i;
    }
}

void worker::BoardWidget::eraseSquares(int x, int y)
{
    for (std::size_t i = 0; i < _squares.size(); ) {
        auto &s = _squares[i];
        if (s.X == x && s.Y == y) {
            _squares.erase(_squares.begin() + i);
            return;
        }
    }
}

void worker::BoardWidget::drawSquares(QPaintEvent *event, QPainter &painter)
{
    Q_UNUSED(event);
    painter.setPen(Qt::red);
    painter.setBrush(Qt::NoBrush);

    for (std::size_t i = 0; i < _squares.size(); ) {
        auto &s = _squares[i];
        QRect rect(s.x, s.y, s.size, s.size);
        painter.drawRect(rect);
        ++i;
    }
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