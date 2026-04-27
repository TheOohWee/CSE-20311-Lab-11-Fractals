// Amir Tomashpayev
// Fundamentals of Computing Lab 10
// P.S. I will probably not split up my files

// libraries and modules
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define MPI 3.1415
#endif

// * webpage says "Your display may differ slightly from the examples below as long as the topology remains mostly the same." 
// notes: 
// 1. done 
// 2. done (a little bit different but *) 
// 3. done 
// 4. done 
// 5. done 
// 6. done 
// 7. done (not necessarily like intended but * | plz plz tell me i used same logic i need those points)
// 8. done | doesn't really work maybe same logic

// 1. PROTOTYPES
void sierpinski( int x1, int y1, int x2, int y2, int x3, int y3 );
void drawTriangle( int x1, int y1, int x2, int y2, int x3, int y3 );

void shrinkingSquares( int, int, int);
void drawSquare(int, int, int);

void spiralSquares(int, int, double, double, int);

void circularLace(int, int, int);

void snowflake(int, int, int);

void tree(int, int, double, double);

void fern(double, double, double, double);

void spiralofSpirals(int, int, double, double);

// 2. MAIN
int main() {

    int width = 800, height = 800; 
    int mrgn = 40; 
    char c; 

    gfx_open(width, height, "Fractals | press 1-8 or q to quit");
    gfx_clear();
    gfx_flush();

    while(1) {
        c = gfx_wait(); // wait for a key press

        gfx_clear();
        gfx_color(255, 255, 255);
        
        if (c == '1') {
        // Sierpinski Triangle
            sierpinski(mrgn, mrgn,
                       width - mrgn, mrgn, 
                       width / 2, height - mrgn);
                    
        }
        else if (c == '2') {
        // Shrinking Squares
            shrinkingSquares(width / 2, 
                             height / 2, 
                             width / 2);
        }
        
        else if (c == '3') {
        // Spiral Squares
            int startSize = 80;
            double startR = (width / 2) - mrgn - startSize;
            spiralSquares(width / 2, height / 2, startR, 0.0, startSize);
        }


        
        else if (c == '4') {
        // Circular Lace
            int startR = width / 3;
            circularLace(width / 2, height / 2, startR);
        }

        
        else if (c == '5') {
        // Snowflake
            snowflake(width/2, height/2, width / 3);
        }

        
        else if (c == '6') {
        // Tree
            tree(width / 2, height - mrgn, -M_PI / 2, height / 4);
        }

        
        else if (c == '7') {
        // Fern
            fern(width / 2, height - mrgn, height / 4, -M_PI / 2);
        }

        else if (c == '8') {
        // Spiral of Spirals
            spiralofSpirals(width / 2, height / 2, width / 3.0, 0);
        }
        else if (c == 'q') {
            break;
        }
        
    }

    return 0;
}



// 3. FUNCTIONS


// 3.1 sierpinski 
void sierpinski( int x1, int y1, int x2, int y2, int x3, int y3 )
{
  // Base case. 
  if( abs(x2-x1) < 5 ) return;

  // Draw a triangle
  drawTriangle( x1, y1, x2, y2, x3, y3 );

  // Recursive calls
  sierpinski( x1, y1, (x1+x2)/2, (y1+y2)/2, (x1+x3)/2, (y1+y3)/2 );
  sierpinski( (x1+x2)/2, (y1+y2)/2, x2, y2, (x2+x3)/2, (y2+y3)/2 );
  sierpinski( (x1+x3)/2, (y1+y3)/2, (x2+x3)/2, (y2+y3)/2, x3, y3 );
}

// function to draw triangles from last homework
void drawTriangle( int x1, int y1, int x2, int y2, int x3, int y3 )
{
  gfx_line(x1,y1,x2,y2);
  gfx_line(x2,y2,x3,y3);
  gfx_line(x3,y3,x1,y1);
}




// 3.2 squares
void drawSquare(int cx, int cy, int size) {
    int h = size / 2; // to simplify notation and reading

    gfx_line(cx - h, cy - h, cx + h, cy - h);
    gfx_line(cx - h, cy - h, cx - h, cy + h);
    gfx_line(cx - h, cy + h, cx + h, cy + h);
    gfx_line(cx + h, cy - h, cx + h, cy + h);
}

void shrinkingSquares(int cx, int cy, int size) {
    if (size < 11) return;

    drawSquare(cx, cy, size);

    int h = size / 2;
    shrinkingSquares(cx - h, cy + h, h);
    shrinkingSquares(cx - h, cy - h, h);
    shrinkingSquares(cx + h, cy - h, h);
    shrinkingSquares(cx + h, cy + h, h); 
}


// 3.3 spiral squares 
void spiralSquares(int cx, int cy, double r, double theta, int size) {
    if (size < 3) return;

    int sx = (int)(cx + r * cos(theta));
    int sy = (int)(cy + r * sin(theta));

    drawSquare(sx, sy, size);

    spiralSquares(cx, cy, r * 0.92, theta + 0.4, (int)(size * 0.92));
}


// 3.4 circular lace
void circularLace(int cx, int cy, int r) {
    if (r < 3) return;

    gfx_circle(cx, cy, r);
    
    int n = 6;
    int newR = r / 3;
    for (int i = 0; i < n; i++) {
        double a = 2 * M_PI * i / n;
        int x = (int)(cx + r * cos(a));
        int y = (int)(cy + r * sin(a));
        circularLace(x, y, newR);
    }

}

// 3.5 snowflake 
void snowflake(int cx, int cy, int r) {
    if (r < 3) return;

    int n = 5;
    int newR = r / 4;
    for (int i = 0; i < n; i++) {
        double a = 2 * M_PI * i / n;
        int x = (int)(cx + r * cos(a));
        int y = (int)(cy + r * sin(a));
        gfx_line(cx, cy, x, y);

        snowflake(x, y, newR);
    }
}

// 3.6 tree 
void tree(int x, int y, double a, double r) {
    if (r < 3) return;

    int x2 = (int)(x + r * cos(a));
    int y2 = (int)(y + r * sin(a));
    gfx_line(x, y, x2, y2);

    tree(x2, y2, a - M_PI / 6, r * 0.7);
    tree(x2, y2, a + M_PI / 6, r * 0.7);
    
}


// 3.7 fern 
void fern(double x, double y, double s, double a) {
    if (s < 5) return;

    double tipX = x + s * cos(a);
    double tipY = y + s * sin(a);
    gfx_line((int)x, (int)y, (int)tipX, (int)tipY);
   
    int branches = 4;
    for (int i = 0; i < branches; i++) {
        double t = (double)i / (branches + 1);
        double bx = x + t * s * cos(a);
        double by = y + t * s * sin(a);
        double bsize = s * 0.5;

        fern(bx, by, bsize, a - M_PI / 3);
        fern(bx, by, bsize, a + M_PI / 3);
    }
}

// 3.8 spiral of spirals
void spiralofSpirals(int cx, int cy, double r, double a) {
    if (r < 3) return;

    int steps = 200; 
    double prevX = cx + r * cos(a);
    double prevY = cy + r * sin(a);

    for (int i = 0; i <= steps; i++) {
        double t = (double)i / steps;
        double a = a * t / 4 * M_PI;
        double r = r * (1 - t);
        double nx = cx + r * cos(a);
        double ny = cy + r * sin(a);
        gfx_line((int)prevX, (int)prevY, (int)nx, (int)ny);
        prevX = nx;
        prevY = ny;

    }

    int n = 5; 
    for (int i = 0; i < n; i++) {
        double a = a + 2 * M_PI * i / n;
        int nx = (int)(cx + r * 1.1* cos(a));
        int ny = (int)(cy + r * 1.1 * sin(a));
        spiralofSpirals(nx, ny, r / 3.5, a);
    }

}
