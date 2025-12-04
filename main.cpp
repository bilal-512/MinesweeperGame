#include <iostream>
#include<queue>
#include <stack>
#include "raylib.h"
using namespace std;

struct Cell { 
    bool isMine = false;
    bool revealed = false;
    bool isFlagged = false;
    int nMines = 0;
};
class Grid { 
private:
    queue<queue<Cell>> grid;
    int rows;
    int cols;
public: 
    Grid(int r, int c) {
    rows = r;
    cols = c;
    initailizeGrid();
    }
    void initailizeGrid() {
        // first clearing the exsisting grid if it still contains any item
        while(!grid.empty())
            grid.pop();
        for (int i = 0; i <rows; i++) {
            queue<Cell> row;
            for (int j = 0; j < cols; j++) {
                row.push(Cell());
            }
            grid.push(row);
        }
    }
    int getRows() {
        return rows;
    }
    int getCols () {
        return cols;
    }
Cell getCell(int rr, int cc) {
    Cell result;

    queue<queue<Cell>> tempGrid;
    int r = 0;

    while (!grid.empty()) {
        queue<Cell> row = grid.front();
        grid.pop();

        queue<Cell> newRow;
        int c = 0;

        while (!row.empty()) {
            Cell cell = row.front();
            row.pop();

            if (r == rr && c == cc) {
                result = cell;
            }

            newRow.push(cell);
            c++;
        }

        tempGrid.push(newRow);
        r++;
    }

    grid = tempGrid; 
    return result;
}

void setCell(int rr, int cc, Cell newCell) {
    queue<queue<Cell>> tempGrid;
    int r = 0;

    while (!grid.empty()) {
        queue<Cell> row = grid.front();
        grid.pop();

        queue<Cell> newRow;
        int c = 0;

        while (!row.empty()) {
            Cell cell = row.front();
            row.pop();

            if (r == rr && c == cc) {
                newRow.push(newCell);
            } else {
                newRow.push(cell);
            }

            c++;
        }

        tempGrid.push(newRow);
        r++;
    }

    grid = tempGrid;
}


    void printGrid() {
        queue<queue<Cell>> tempGrid;
        for(int i =0; i < rows; i++) {
            queue<Cell> row = grid.front();
            grid.pop();
            queue<Cell> tempRow;
            for (int j = 0; j < cols; j++) {
                Cell cell = row.front();
                row.pop();
                if (cell.isMine)
                    cout << "*";
                else 
                    cout << cell.nMines << " ";
                tempRow.push(cell);
            }
            cout << endl;
            tempGrid.push(tempRow);
        }
        grid = tempGrid;
    }
};
void shuffleQueue(queue<queue<int>> &q) {
    stack<queue<int>> st;
    while (!q.empty()) {
        st.push(q.front());
        q.pop();
    }
    while (!st.empty()) {
        int size = st.size();
        int pick = rand() % size;

        stack<queue<int>> temp;

        while (pick--) {
            temp.push(st.top());
            st.pop();
        }
        queue<int> chosen = st.top();
        st.pop();
        while (!temp.empty()) {
            st.push(temp.top());
            temp.pop();
        }
        q.push(chosen);
    }
}


void placeMines(Grid &g, float level) {
    int rows = g.getRows();
    int cols = g.getCols();
    int totalCells = rows * cols;
    int mineCount = totalCells * level + 0.5f;

    queue<queue<int>> positions;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            queue<int> coords;
            coords.push(r);
            coords.push(c);
            positions.push(coords);
        }
    }

    shuffleQueue(positions);
    for (int i = 0; i < mineCount; i++) {
        queue<int> coords = positions.front();
        positions.pop();
        int r = coords.front(); coords.pop();
        int c = coords.front(); coords.pop();
        Cell cell = g.getCell(r, c);
        cell.isMine = true;
        g.setCell(r, c, cell);
    }
}


int numberOfMines(Grid &g, int r, int c) {
    int rows = g.getRows();
    int cols = g.getCols();
    int count = 0;
    if (r-1 >=0 && c-1 >= 0) {
        Cell cell = g.getCell(r-1, c-1);
        if(cell.isMine)
            count++;
    }
    if(r-1 >= 0) {
        Cell cell = g.getCell(r-1, c);
        if (cell.isMine) count++;

        
        
    }
    if (r - 1 >= 0 && c+1 < cols) {
        Cell cell = g.getCell((r - 1), c + 1);
        if (cell.isMine) count++;
        
    }
    if (c-1 >= 0) {
        Cell cell = g.getCell(r, c-1);
        if (cell.isMine) count++;
    }
     if ( c+1 < cols) {
        Cell cell = g.getCell(r, c+1);
        if (cell.isMine) count++;
    }
    if (r+1 < rows && c-1 >= 0) {
        Cell cell = g.getCell(r+1, c-1);
        if (cell.isMine) count++;
    }
    if (r+1 < rows) {
        Cell cell = g.getCell(r+1, c);
        if (cell.isMine) count++;
    }

    if (r+1 < rows && c+1 < cols) {
        Cell cell = g.getCell(r+1, c+1);
        if (cell.isMine) count++;
    }
    return count;
}

int revealCell(Grid &g, int r, int c) {
    Cell cell = g.getCell(r, c);
    if(cell.revealed) {
        return 0;
    }
    if (cell.isMine) {
        cell.revealed = true;
        g.setCell(r,c,cell);
        return 1; // 1 for game over;
    }
    cell.revealed = true;
    g.setCell(r,c,cell);
    if (cell.nMines == 0) {
        return 2; // 2 for floodfill;
    }
    return 0;
}

void floodFill(Grid &g, int sr, int sc) {
    int rows = g.getRows();
    int cols = g.getCols();
    
    queue<queue<int>> q;
    queue<int> start;
    start.push(sr);
    start.push(sc);
    q.push(start);
    while(!q.empty()) {
        queue<int> current = q.front();
        q.pop();
        int r = current.front();
        current.pop();
        int c = current.front();
        current.pop();
        Cell cell = g.getCell(r, c);
        
        if (!cell.revealed) {
            cell.revealed = true;
            g.setCell(r,c,cell);
        }
        if(cell.nMines != 0) {
            continue;
        }
        for (int dr = -1; dr<=1; dr++) {
            for (int dc = -1; dc <= 1; dc ++) {
                if (dr == 0 && dc == 0) {
                    continue;
                }
                int nr = r+dr;
                int nc = c +dc;
                if (nr <0 || nc< 0 || nr >= rows || nc>= cols)
                    continue;
                Cell neighbourCell = g.getCell(nr, nc );
                if (!neighbourCell.revealed && !neighbourCell.isMine){
    
                    queue<int> cords;
                    cords.push(nr);
                    cords.push(nc);
                    q.push(cords);
                }
            }
        }
    }
}
class Game {
private:
    Grid grid;
    bool gameOver;
    bool win;
    float mineLvl;
public:
    Game(int rows, int cols, float l): grid(rows, cols) {   
        gameOver = false;
        win = false;
        mineLvl = l;
        initailize();
        
    }
    void initailize() {
        grid.initailizeGrid();
        placeMines(grid, mineLvl);
        int rows = grid.getRows();
        int cols = grid.getCols();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Cell cell = grid.getCell(r, c);
                if (!cell.isMine) {
                    cell.nMines = numberOfMines(grid,r,c);
                    grid.setCell(r,c,cell);
                }
            }
        }
        gameOver = false;
        win = false;
    }
    
    void click(int r, int c) {
        if (gameOver)
            return;
        int result = revealCell(grid, r, c);
        if (result == 1) {
            gameOver = true;
            win = false;
            revealAllMines();
            return;
        }
        if (result == 2) {
            floodFill(grid, r,c);
        }
        if (checkWin()) {
            gameOver = true;
            win = true;
        }
    }
    bool isGameOver() {
        return gameOver;
    }
    bool hasWon() {
        return win;
    }
    Grid& getGrid() {
        return grid;
    }
private:
    void revealAllMines() {
        int rows = grid.getRows();
        int cols = grid.getCols();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Cell cell = grid.getCell(r, c);
                if (cell.isMine) {
                    cell.revealed = true;
                    grid.setCell(r, c, cell);
                }
            }
        }
    }
    bool checkWin() {
        int rows = grid.getRows();
        int cols = grid.getCols();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Cell cell = grid.getCell(r,c);
                if (!cell.isMine && !cell.revealed) {
                    return false;
                }
            }
        }
        return true;
    }
};


int main() {
    const int SCREEN_WIDTH  = 1280;
    const int SCREEN_HEIGHT = 720;
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Minesweeper - Difficulty Menu");
    SetTargetFPS(60);
    bool inMenu = true;
    int rows = 10, cols = 10;
    float difficulty = 0.15f;   

    while (inMenu && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Select Difficulty", 440, 150, 50, BLACK);
        Rectangle easyBtn   = { 500, 260, 300, 60 };
        Rectangle medBtn    = { 500, 350, 300, 60 };
        Rectangle hardBtn   = { 500, 440, 300, 60 };
        DrawRectangleRec(easyBtn, LIGHTGRAY);
        DrawText("EASY", easyBtn.x + 95, easyBtn.y + 15, 30, DARKGREEN);
        DrawRectangleRec(medBtn, LIGHTGRAY);
        DrawText("MEDIUM", medBtn.x + 65, medBtn.y + 15, 30, ORANGE);
        DrawRectangleRec(hardBtn, LIGHTGRAY);
        DrawText("HARD", hardBtn.x + 95, hardBtn.y + 15, 30, RED);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 m = GetMousePosition();
            if (CheckCollisionPointRec(m, easyBtn)) {
                rows = cols = 8;
                difficulty = 0.10f;
                inMenu = false;
            }
            if (CheckCollisionPointRec(m, medBtn)) {
                rows = cols = 12;
                difficulty = 0.15f;
                inMenu = false;
            }
            if (CheckCollisionPointRec(m, hardBtn)) {
                rows = cols = 16;
                difficulty = 0.20f;
                inMenu = false;
            }
        }

        EndDrawing();
    }

    if (WindowShouldClose()) {
        CloseWindow();
        return 0;
    }
    Game game(rows, cols, difficulty);

    int leftPanelWidth  = SCREEN_WIDTH / 3;
    int rightPanelWidth = SCREEN_WIDTH - leftPanelWidth;

    int cellWidth  = rightPanelWidth / cols;
    int cellHeight = SCREEN_HEIGHT / rows;
    int CELL_SIZE  = (cellWidth < cellHeight) ? cellWidth : cellHeight;

    int gridWidth  = CELL_SIZE * cols;
    int gridHeight = CELL_SIZE * rows;

    int offsetX = leftPanelWidth + (rightPanelWidth - gridWidth) / 2;
    int offsetY = (SCREEN_HEIGHT - gridHeight) / 2;

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mouse = GetMousePosition();

            if (mouse.x >= offsetX && mouse.x < offsetX + gridWidth &&
                mouse.y >= offsetY && mouse.y < offsetY + gridHeight)
            {
                int c = (mouse.x - offsetX) / CELL_SIZE;
                int r = (mouse.y - offsetY) / CELL_SIZE;
                game.click(r, c);
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(0, 0, leftPanelWidth, SCREEN_HEIGHT, LIGHTGRAY);
        DrawText("Minesweeper Info", 20, 20, 30, BLACK);
        DrawText(TextFormat("Mines: %d", (int)(rows * cols * difficulty)),
                 20, 70, 20, RED);
        DrawText(game.isGameOver() ? (game.hasWon() ? "YOU WIN!" : "GAME OVER!") : "Playing...",
                 20, 110, 25, BLUE);
        Grid &g = game.getGrid();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Cell cell = g.getCell(r, c);

                int x = offsetX + c * CELL_SIZE;
                int y = offsetY + r * CELL_SIZE;
                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, cell.revealed ? WHITE : LIGHTGRAY);
                DrawRectangleLines(x, y, CELL_SIZE, CELL_SIZE, DARKGRAY);
                if (cell.revealed) {
                    if (cell.isMine)
                        DrawCircle(x + CELL_SIZE / 2, y + CELL_SIZE / 2, CELL_SIZE / 4, RED);
                    else if (cell.nMines > 0)
                        DrawText(TextFormat("%d", cell.nMines), x + CELL_SIZE / 3, y + CELL_SIZE / 4,CELL_SIZE / 2, BLUE);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
