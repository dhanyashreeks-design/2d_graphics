#include <stdio.h>
#include <stdlib.h>
#define ROWS 20
#define COLS 50
#define MAX_OBJECTS 100
// 2D character array representing the drawing canvas
char canvas[ROWS][COLS];
// Structure to store a shape object's data
typedef struct {
    int id;       // Unique object identifier
    int type;     // 1: Rectangle, 2: Line, 3: Triangle, 4: Circle
    int x1, y1;   // Point 1 (or Center X, Y for Circle)
    int x2, y2;   // Point 2 (or Radius for Circle, stored in x2)
    int x3, y3;   // Point 3 (used only for Triangle)
    int active;   // 1 if object is active, 0 if deleted
} Object;
Object objects[MAX_OBJECTS];
int objectCount = 0;
/* Clears the canvas by filling it with empty pixels ('_') */
void clearCanvas() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            canvas[i][j] = '_';
        }
    }
}
/* Draws a single pixel ('*') at (x, y) if within canvas boundaries */
void drawPixel(int x, int y) {
    if (x >= 0 && x < COLS && y >= 0 && y < ROWS) {
        canvas[y][x] = '*';
    }
}
/* Draws a line from (x1, y1) to (x2, y2) using Bresenham's line algorithm */
void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;
    while (1) {
        drawPixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}
/* Draws the outline of a rectangle using horizontal and vertical segments */
void drawRectangle(int x1, int y1, int x2, int y2) {
    drawLine(x1, y1, x2, y1); // Top edge
    drawLine(x2, y1, x2, y2); // Right edge
    drawLine(x2, y2, x1, y2); // Bottom edge
    drawLine(x1, y2, x1, y1); // Left edge
}
/* Draws a triangle by connecting three vertices with lines */
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}
/* Draws the outline of a circle using the Midpoint Circle algorithm */
void drawCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int d = 3 - 2 * r;
    while (y >= x) {
        drawPixel(xc + x, yc + y);
        drawPixel(xc - x, yc + y);
        drawPixel(xc + x, yc - y);
        drawPixel(xc - x, yc - y);
        drawPixel(xc + y, yc + x);
        drawPixel(xc - y, yc + x);
        drawPixel(xc + y, yc - x);
        drawPixel(xc - y, yc - x);
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
    }
}
/* Reconstructs the canvas from all active objects and displays it */
void displayPicture() {
    clearCanvas();
    for (int i = 0; i < objectCount; i++) {
        if (!objects[i].active) continue;
        switch (objects[i].type) {
            case 1:
                drawRectangle(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);
                break;
            case 2:
                drawLine(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);
                break;
            case 3:
                drawTriangle(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2, objects[i].x3, objects[i].y3);
                break;
            case 4:
                drawCircle(objects[i].x1, objects[i].y1, objects[i].x2); // x2 is radius
                break;
        }
    }
    printf("\n--- Drawing Canvas (%dx%d) ---\n", COLS, ROWS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
    printf("-------------------------------\n\n");
}
/* Prompts user for coordinates and appends a new object to the list */
void addObject(int type) {
    if (objectCount >= MAX_OBJECTS) {
        printf("Error: Max object capacity reached!\n");
        return;
    }
    Object obj;
    obj.id = objectCount + 1;
    obj.type = type;
    obj.active = 1;
    if (type == 1) {
        printf("Enter top-left coordinates (x1 y1) and bottom-right (x2 y2): ");
        scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
    } else if (type == 2) {
        printf("Enter start coordinates (x1 y1) and end (x2 y2): ");
        scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
    } else if (type == 3) {
        printf("Enter vertex 1 (x1 y1), vertex 2 (x2 y2), and vertex 3 (x3 y3): ");
        scanf("%d %d %d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2, &obj.x3, &obj.y3);
    } else if (type == 4) {
        printf("Enter center coordinates (x y) and radius: ");
        scanf("%d %d %d", &obj.x1, &obj.y1, &obj.x2);
    }
    objects[objectCount++] = obj;
    printf("Successfully added Object ID %d!\n", obj.id);
}
/* Deletes an object by setting its active flag to 0 */
void deleteObject() {
    int id;
    printf("Enter Object ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < objectCount; i++) {
        if (objects[i].id == id && objects[i].active) {
            objects[i].active = 0;
            printf("Object ID %d deleted successfully!\n", id);
            return;
        }
    }
    printf("Object ID %d not found or already deleted.\n", id);
}
/* Modifies the shape parameters of an existing active object */
void modifyObject() {
    int id;
    printf("Enter Object ID to modify: ");
    scanf("%d", &id);
    for (int i = 0; i < objectCount; i++) {
        if (objects[i].id == id && objects[i].active) {
            printf("Modifying Object %d (Type: %d)\n", id, objects[i].type);
            if (objects[i].type == 1) {
                printf("Current Rectangle: (%d,%d) to (%d,%d)\n", objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);
                printf("Enter new top-left (x1 y1) and bottom-right (x2 y2): ");
                scanf("%d %d %d %d", &objects[i].x1, &objects[i].y1, &objects[i].x2, &objects[i].y2);
            } else if (objects[i].type == 2) {
                printf("Current Line: (%d,%d) to (%d,%d)\n", objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);
                printf("Enter new start (x1 y1) and end (x2 y2): ");
                scanf("%d %d %d %d", &objects[i].x1, &objects[i].y1, &objects[i].x2, &objects[i].y2);
            } else if (objects[i].type == 3) {
                printf("Current Triangle: (%d,%d), (%d,%d), (%d,%d)\n", objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2, objects[i].x3, objects[i].y3);
                printf("Enter new three vertices (x1 y1 x2 y2 x3 y3): ");
                scanf("%d %d %d %d %d %d", &objects[i].x1, &objects[i].y1, &objects[i].x2, &objects[i].y2, &objects[i].x3, &objects[i].y3);
            } else if (objects[i].type == 4) {
                printf("Current Circle: center (%d,%d), radius %d\n", objects[i].x1, objects[i].y1, objects[i].x2);
                printf("Enter new center (x y) and radius: ");
                scanf("%d %d %d", &objects[i].x1, &objects[i].y1, &objects[i].x2);
            }
            printf("Object ID %d modified successfully!\n", id);
            return;
        }
    }
    printf("Object ID %d not found or inactive.\n", id);
}
/* Main driver function providing the menu-driven command interface */
int main() {
    int choice;
    printf("=== 2D Graphics Canvas Editor ===\n");
    printf("Canvas boundaries: Width (X) = 0 to %d, Height (Y) = 0 to %d\n", COLS - 1, ROWS - 1);
    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Rectangle\n");
        printf("2. Add Line\n");
        printf("3. Add Triangle\n");
        printf("4. Add Circle\n");
        printf("5. Delete Object\n");
        printf("6. Modify Object\n");
        printf("7. Display Picture\n");
        printf("8. Exit\n");
        printf("Enter your choice (1-8): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        if (choice >= 1 && choice <= 4) {
            addObject(choice);
        } else if (choice == 5) {
            deleteObject();
        } else if (choice == 6) {
            modifyObject();
        } else if (choice == 7) {
            displayPicture();
        } else if (choice == 8) {
            printf("Exiting. Thank you!\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
