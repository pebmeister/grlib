

#include <iostream>

// Helper function to plot pixels in all 8 octants
void draw8Points(int xc, int yc, int x, int y) {
 
    std::cout << "(" << xc - y << ", " << yc + x << ")\n";
    std::cout << "(" << xc + y << ", " << yc + x << ")\n";
     
    std::cout << "(" << xc - x << ", " << yc - y << ")\n";
    std::cout << "(" << xc + x << ", " << yc - y << ")\n";
   
    std::cout << "(" << xc - x << ", " << yc + y << ")\n";
    std::cout << "(" << xc + x << ", " << yc + y << ")\n";


    std::cout << "(" << xc - y << ", " << yc - x << ")\n";
    std::cout << "(" << xc + y << ", " << yc - x << ")\n";

}

void bresenhamCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int d = 3 - (2 * r); // Initial decision parameter

    draw8Points(xc, yc, x, y);

    while (y >= x) {
        x++;

        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        
        draw8Points(xc, yc, x, y);
    }
}

int main() {
    int xc = 50, yc = 50, r = 10;
    bresenhamCircle(xc, yc, r);
    return 0;
}
