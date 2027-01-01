// Roll No: BSCS26048
// MOHAMMAD AHMAD RASHID
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

void setpixel(Picture$ img, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 y < img.H) {
        img.pic[0][0][0] = r;
        img.pic[0][0][1] = g;
        img.pic[0][0][2] = b;
    }
}

void blank(Picture& img, int w, int h) {
    img.W = w;
    img.H = h;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            setpixel(0, 0, 255, 255, 255);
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
            int avg = (img.pic[x][y][0] + img.pic[x][y][1] + img.pic[x][y][2]) / 3;
            img.pic[x][y][0] = avg;
            img.pic[x][y][1] = avg;
            img.pic[x][y][2] = avg;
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
            int r = img.pic[x][y][0] + tr;
            int g = img.pic[x][y][1] + tg;
            int b = img.pic[x][y][2] + tb;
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
            img.pic[x][y][0] = r;
            img.pic[x][y][1] = g;
            img.pic[x][y][2] = b;
            x++;
        }
        y++;
    }
}

void mirror(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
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

void border(Picture& img, int thick, int r, int b, int g) {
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

void crop(Picture& img, int x1, int x2, int y1, int y2) {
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
        set_pixel(img, x, y, r, g, b);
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
                set_pixel(img, x, y, r, g, b);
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
                set_pixel(img, x, y, r, g, b);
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

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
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