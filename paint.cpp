// Roll No: BSCS26048
// MOHAMMAD AHMAD RASHID
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

void setpixel(Picture& img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

void blank(Picture& img, int w, int h) {
    img.W = w;
    img.H = h;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            setpixel(img, x, y, 255, 255, 255);
            x++;
        }
        y++;
    }
}

void grey(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int avg = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            img.pic[y][x][0] = avg;
            img.pic[y][x][1] = avg;
            img.pic[y][x][2] = avg;
            x++;
        }
        y++;
    }
}

void red(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

void tint(Picture& img, int tr, int tg, int tb) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int r = img.pic[y][x][0] + tr;
            int g = img.pic[y][x][1] + tg;
            int b = img.pic[y][x][2] + tb;
            if (r > 255)
                r = 255;
            if (r < 0)
                r = 0;
            if (g > 255)
                g = 255;
            if (g < 0)
                g = 0;
            if (b > 255)
                b = 255;
            if (b < 0)
                b = 0;
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}

void mirror(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W / 2) {
            int opp = img.W - x - 1;
            int i = 0;
            while (i < 3) {
                unsigned char temp = img.pic[x][y][i];
                img.pic[x][y][i] = img.pic[opp][y][i];
                img.pic[opp][y][i] = temp;
                i++;
            }
            x++;
        }
        y++;
    }
}

void border(Picture& img, int thick, int r, int g, int b) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            if (x<thick || x> img.W - thick || y<thick || y> img.H - thick) {
                setpixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}

void frame(Picture& img, int thick) {
    border(img, thick, 139, 69, 19);
    border(img, thick / 2, 210, 180, 140);
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    Picture temp;
    temp.W = x2 - x1;
    temp.H = y2 - y1;
    int y = 0;
    while (y < temp.H) {
        int x = 0;
        while (x < temp.W) {
            int c = 0;
            while (c < 3) {
                temp.pic[x][y][c] = img.pic[x1 + x][y1 + y][c];
                c++;
            }
            x++;
        }
        y++;
    }
    img = temp;
}

void stretch(Picture& img, int newW, int newH) {
    if (newW > 1000)
        newW = 1000;
    if (newH > 1000)
        newH = 1000;
    Picture temp;
    temp.W = newW;
    temp.H = newH;
    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int oldX = x * img.W / newW;
            int oldY = y * img.H / newH;
            int c = 0;
            while (c < 3) {
                temp.pic[x][y][c] = img.pic[oldX][oldY][c];
                c++;
            }
            x++;
        }
        y++;
    }
    img = temp;
}

void scale(Picture& img, double factor) {
    int newW = img.W * factor;
    int newH = img.H * factor;
    stretch(img, newW, newH);
}

int readnumber(string prompt) {
    int num;
    cout << prompt;
    cin >> num;
    return num;
}

void line(Picture& img, int x1, int y1, int x2, int y2, int r, int g, int b) {
    int steps = abs(x2 - x1);
    if (abs(y2 - y1) > steps) steps = abs(y2 - y1);
    if (steps == 0) {
        setpixel(img, x1, y1, r, g, b);
        return;
    }
    int i = 0;
    while (i <= steps) {
        int x = x1 + (x2 - x1) * i / steps;
        int y = y1 + (y2 - y1) * i / steps;
        setpixel(img, x, y, r, g, b);
        i++;
    }
}

void rectangle(Picture& img, int x, int y, int w, int h, int r, int g, int b) {
    line(img, x, y, x + w, y, r, g, b);
    line(img, x, y + h, x + w, y + h, r, g, b);
    line(img, x, y, x, y + h, r, g, b);
    line(img, x + w, y, x + w, y + h, r, g, b);
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int r, int g, int b) {
    line(img, x1, y1, x2, y2, r, g, b);
    line(img, x2, y2, x3, y3, r, g, b);
    line(img, x3, y3, x1, y1, r, g, b);
}

void circle(Picture& img, int cx, int cy, int radius, int r, int g, int b) {
    int y = cy - radius;
    while (y <= cy + radius) {
        int x = cx - radius;
        while (x <= cx + radius) {
            int dx = x - cx;
            int dy = y - cy;
            double dist = sqrt(dx * dx + dy * dy);
            if (dist >= radius - 1 && dist <= radius + 1) {
                setpixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}

void arc(Picture& img, int cx, int cy, int radius, int r, int g, int b) {
    int y = cy - radius;
    while (y <= cy) { //
        int x = cx - radius;
        while (x <= cx + radius) {
            int dx = x - cx;
            int dy = y - cy;
            double dist = sqrt(dx * dx + dy * dy);
            if (dist >= radius - 1 && dist <= radius + 1) {
                setpixel(img, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}

void shape(Picture& img, int type, int x, int y, int size, int r, int g, int b) {
    if (type == 1) {
        rectangle(img, x, y, size, size, r, g, b);
    }
    else if (type == 2) {
        circle(img, x, y, size, r, g, b);
    }
    else if (type == 3) {
        triangle(img, x, y - size, x - size, y + size, x + size, y + size, r, g, b);
    }
}

void text(Picture& img, int x, int y, string msg, int r, int g, int b) {
    int i = 0;
    while (i < msg.length()) {
        char ch = msg[i];
        int ox = x + i * 10;
        if (ch == 'H' || ch == 'h') {
            line(img, ox, y, ox, y + 12, r, g, b);
            line(img, ox + 6, y, ox + 6, y + 12, r, g, b);
            line(img, ox, y + 6, ox + 6, y + 6, r, g, b);
        }
        else if (ch == 'I' || ch == 'i') {
            line(img, ox + 3, y, ox + 3, y + 12, r, g, b);
        }
        else if (ch == 'O' || ch == 'o') {
            rectangle(img, ox, y, 6, 12, r, g, b);
        }
        else if (ch == 'T' || ch == 't') {
            line(img, ox, y, ox + 6, y, r, g, b);
            line(img, ox + 3, y, ox + 3, y + 12, r, g, b);
        }
        else if (ch == 'L' || ch == 'l') {
            line(img, ox, y, ox, y + 12, r, g, b);
            line(img, ox, y + 12, ox + 6, y + 12, r, g, b);
        }
        else if (ch != ' ') {
            rectangle(img, ox, y, 6, 12, r, g, b);
        }
        i++;
    }
}

bool load_bmp(Picture& img, string filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Could not open file: " << filename << endl;
        return false;
    }

    unsigned char header[54];
    file.read((char*)header, 54);
    img.W = header[18] + (header[19] << 8) + (header[20] << 16) + (header[21] << 24);
    img.H = header[22] + (header[23] << 8) + (header[24] << 16) + (header[25] << 24);

    int padding = (4 - (img.W * 3) % 4) % 4;

    int y = img.H - 1;
    while (y >= 0) {
        int x = 0;
        while (x < img.W) {
            unsigned char bgr[3];
            file.read((char*)bgr, 3);
            img.pic[y][x][0] = bgr[2];
            img.pic[y][x][1] = bgr[1];
            img.pic[y][x][2] = bgr[0];
            x = x + 1;
        }
        file.ignore(padding);
        y = y - 1;
    }
    return true;
}

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main() {
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 30;
            img.pic[y][x][1] = 120;
            img.pic[y][x][2] = 220;
            x++;
        }
        y++;
    }

    int curR = 255, curG = 255, curB = 0; // Yellow brush

    cout << "Left Mouse: paint | Q: quit | O: load BMP\n";
    cout << "G: grey | R: red | T: tint | M: mirror | B: border | F: frame\n";
    cout << "C: crop | S: scale | E: stretch\n";
    cout << "L: line | 1: rect | 2: circle | 3: arc | 4: triangle | 5: shape | X: text\n";

    while (display(img, 60)) {
        Position pos = get_mouse_pos();

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_mouse_left_pressed()) {
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        if (is_mouse_left_down()) {
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    setpixel(img, pos.x + dx, pos.y + dy, curR, curG, curB);
                    dx++;
                }
                dy++;
            }
        }

        // Load BMP
        if (is_key_pressed('O')) {
            string fname;
            cout << "BMP filename: ";
            cin >> fname;
            load_bmp(img, fname);
        }

        // Filters
        if (is_key_pressed('G')) grey(img);
        if (is_key_pressed('R')) red(img);
        if (is_key_pressed('T')) tint(img, 30, 0, -20);

        // Image edits
        if (is_key_pressed('M')) mirror(img);
        if (is_key_pressed('B')) border(img, 10, 0, 0, 0);
        if (is_key_pressed('F')) frame(img, 20);
        if (is_key_pressed('C')) {
            int w = readnumber("Crop width: ");
            int h = readnumber("Crop height: ");
            crop(img, 0, 0, w, h);
        }
        if (is_key_pressed('S')) scale(img, 0.5);
        if (is_key_pressed('E')) {
            int w = readnumber("New width: ");
            int h = readnumber("New height: ");
            stretch(img, w, h);
        }

        // Shapes (drawn at mouse cursor)
        if (is_key_pressed('L')) line(img, pos.x, pos.y, pos.x + 60, pos.y + 40, curR, curG, curB);
        if (is_key_pressed('1')) rectangle(img, pos.x, pos.y, 60, 40, curR, curG, curB);
        if (is_key_pressed('2')) circle(img, pos.x, pos.y, 30, curR, curG, curB);
        if (is_key_pressed('3')) arc(img, pos.x, pos.y, 30, curR, curG, curB);
        if (is_key_pressed('4')) triangle(img, pos.x, pos.y - 30, pos.x - 30, pos.y + 30, pos.x + 30, pos.y + 30, curR, curG, curB);
        if (is_key_pressed('5')) {
            int type = readnumber("Shape (1=Rect, 2=Circle, 3=Triangle): ");
            shape(img, type, pos.x, pos.y, 30, curR, curG, curB);
        }

        // Text
        if (is_key_pressed('X')) {
            string msg;
            cout << "Enter text: ";
            cin >> msg;
            text(img, pos.x, pos.y, msg, curR, curG, curB);
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/