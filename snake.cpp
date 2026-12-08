#include <iostream>
#include <vector>
#include <windows.h>
#include <chrono>
#include <thread>
#include <atomic>
#include <math.h>

using namespace std; 
std::atomic<bool> event1 = false;
char answer;
std::atomic<int> gamestate = 1;
std::atomic<int> vec = 2;
vector<vector<int>> matrix = {};
string keyinput = "D";

class Snake {
    public:
    int health;
    vector<vector<int>> len = { {1, 0}, {2, 0} };
};
void _sleep_(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}
void randit(int len) {
    int random_x = rand() % 20;
    int random_y = rand() % 20;

    matrix[random_y][random_x] = len + 30;


    
};
void init() {
    vec = 2;
    matrix.clear();
    HANDLE jOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(jOut, {0, 0});
    
    for (int i = 0; i < 20; i++) {
        vector<int> line = {};
        for (int j = 0; j < 20; j++) {
            line.push_back(0);
            std::cout << 0 << " ";
        };
        matrix.push_back(line);
        std::cout << "\n";
    }
    randit(2);
};
void update(vector<vector<int>>& input, int cas) {
    int last = input.size() - 1;
    vector<int> lastcoords = input[last];
    int x = lastcoords[0];
    int y = lastcoords[1];
    switch (cas) {
        case 1:
           y--;
           break;
        case 2:
           x++;
           break;
        case 3:
           y++;
           break;
        case 4:
           x--;
           break;
    };

    
    if (y > matrix.size() - 1 || x > matrix[0].size() - 1 || y < 0 || x < 0 ) {
        gamestate = 0;
    } else {    
    if (matrix[y][x] == 1) {
        gamestate = 0;
    } else {
    if (matrix[y][x] > 1) {
        randit(last);
    };
    
    
    input.push_back({x, y});

    if (matrix[y][x] == 0) {input.erase(input.begin());};
    }}
};

void listener() {
    while (gamestate == 1) { 
    if (((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000)) && vec != 3) {
            vec = 1;
        };
        if (((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) && vec != 2) {
            vec = 4;
        };
        if (((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) && vec != 1) {
            vec = 3;
        };
        if (((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) && vec != 4) {
            vec = 2;
        };
        if (GetAsyncKeyState('E') & 0x8000) {
            gamestate = 0;
        };
        _sleep_(10);
    };
}
void reset() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD Position;
    Position.X = 0;
    Position.Y = 0;

    SetConsoleCursorPosition(out, Position);
};
void score(Snake p) {
    if (gamestate == 1) {
    HANDLE out2 = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(out2, {0, 25});

    std::cout << p.len.size() << string(40, ' ');
    } else {
    HANDLE out3 = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(out3, {0, 25});

    std::cout << "Game over! Score: " << p.len.size();
    }
}
char retry() {
        event1 = true;
        _sleep_(3000);
        std::cout << "Do you want to retry? Y/n : ";
        cin >> answer;
        event1 = false;
        return answer;
        
}

void game() {
    init();
    thread Input(listener);
    Snake snake1;
    while (gamestate == 1) {
    
    
        
        // cin >> keyinput ;

        // if (keyinput == "D") {
        //     vec = 2;
        // };
        // if (keyinput == "S") {
        //     vec = 3;
        // };
        // if (keyinput == "A") {
        //     vec = 4;
        // };
        // if (keyinput == "W") {
        //     vec = 1;
        // };
        // if (keyinput == "E") {
        //     gamestate = 0;
        // };

        switch (vec) {
            case 1: 
               update(snake1.len, vec);
               break;
            case 2: 
               update(snake1.len, vec);
               break;
            case 3:
               update(snake1.len, vec);
               break;
            case 4:  
               update(snake1.len, vec);
        };
        reset();
        for (vector<int> i : snake1.len) {
            int x = i[0];
            int y = i[1];

            matrix[y][x] = 1;

            
        };
        vector<int> start = snake1.len[0];
            int start_x = start[0];
            int start_y = start[1];
            matrix[start_y][start_x] = 0;
        for (vector<int> i : matrix) {
            for (int j : i) {
                std::cout << j << "  ";
            };
            std::cout << "\n";
        };
        score(snake1);
        
        _sleep_(50);
    }

    if (gamestate == 0) {
        Input.join();
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

        SetConsoleCursorPosition(hOut, {0, 25});

        std::cout << "Game over! Score: " << snake1.len.size() << "\r"; 

        answer = retry();
            if (answer == 'Y') {
                std::cout << "";
                gamestate = 1;
                init();
                snake1.len = { {1, 0}, {2, 0} };
                
                
            } else if (answer == 'n') {
                gamestate = 0;
            } else {
                std::cout << "Unknown comand";
                retry();
            }
            
        
    }
}
int main() {
    while (gamestate == 1) {
    game();
    }
    return 0;
}