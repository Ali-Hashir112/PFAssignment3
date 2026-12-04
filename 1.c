#include <stdio.h>
#include <math.h>
#include <stdlib.h>

struct dot
{
    int type;
    float x;
    float y;
};

struct line
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
};

struct triangle
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
};

struct square
{
    int type;
    float x;
    float y;
    float side;
};

struct rectangle
{
    int type;
    float x;
    float y;
    float width;
    float height;
};

float length(float x1, float y1, float x2, float y2)
{
    float a = (x2 - x1) * (x2 - x1);
    float b = (y2 - y1) * (y2 - y1);

    return sqrt(a + b);
}

/* propertyType: 1 = Area, 2 = Perimeter/Length, 3 = Distance from origin.
   Returns 0 when the property does not apply to the shape. */
float calculateProperty(void *shapePtr, int propertyType)
{
    int type = *(int*)shapePtr;
    switch (type)
    {
    case 0:
        struct dot* dotPtr = (struct dot*)shapePtr;
        switch (propertyType)
        {
        case 1:
            return 0;   /* a dot has no area */
        case 2:
            return 0;   /* a dot has no perimeter */
        case 3:
            return length(0, 0, dotPtr->x, dotPtr->y);
        default:
            return 0;
        }
    case 1:
        struct line* linePtr = (struct line*)shapePtr;
        switch (propertyType)
        {
        case 1:
            return 0;   /* a line has no area */
        case 2:
            return length(linePtr->x1, linePtr->y1, linePtr->x2, linePtr->y2);
        case 3:
            return length(0, 0, linePtr->x1, linePtr->y1);
        default:
            return 0;
        }
    case 2:
        struct triangle* triPtr = (struct triangle*)shapePtr;

        float a = length(triPtr->x1, triPtr->y1, triPtr->x2, triPtr->y2);
        float b = length(triPtr->x2, triPtr->y2, triPtr->x3, triPtr->y3);
        float c = length(triPtr->x3, triPtr->y3, triPtr->x1, triPtr->y1);

        switch (propertyType)
        {
        case 1:
            float s = (a + b + c) / 2;
            return sqrt(s * (s - a) * (s - b) * (s - c));
        case 2:
            return a + b + c;
        case 3:
            return length(0, 0, triPtr->x1, triPtr->y1);
        default:
            return 0;
        }
    case 3:
        struct square* sqPtr = (struct square*)shapePtr;
        switch (propertyType)
        {
        case 1:
            return sqPtr->side * sqPtr->side;
        case 2:
            return 4 * sqPtr->side;
        case 3:
            return length(0, 0, sqPtr->x, sqPtr->y);
        default:
            return 0;
        }
    case 4:
        struct rectangle* rectPtr = (struct rectangle*)shapePtr;
        switch (propertyType)
        {
        case 1:
            return rectPtr->height * rectPtr->width;
        case 2:
            return (rectPtr->height * 2) + (rectPtr->width * 2);
        case 3:
            return length(0, 0, rectPtr->x, rectPtr->y);
        default:
            return 0;
        }
    default:
        return 0;   /* unknown shape */
    }
}

int main()
{
    const int COUNT = 5;
    void *shapes[5];

    struct dot* dot1 = malloc(sizeof(struct dot));
    struct line* line1 = malloc(sizeof(struct line));
    struct triangle* tri1 = malloc(sizeof(struct triangle));
    struct square* sq1 = malloc(sizeof(struct square));
    struct rectangle* rect1 = malloc(sizeof(struct rectangle));

    if (!dot1 || !line1 || !tri1 || !sq1 || !rect1)
    {
        printf("Memory allocation failed.\n");
        free(dot1);
        free(line1);
        free(tri1);
        free(sq1);
        free(rect1);
        return 1;
    }

    dot1->type = 0;
    dot1->x = 2.1;
    dot1->y = 3.1;
    shapes[0] = dot1;

    line1->type = 1;
    line1->x1 = 3.7;
    line1->y1 = 1;
    line1->x2 = 6.7;
    line1->y2 = 10.4;
    shapes[1] = line1;

    tri1->type = 2;
    tri1->x1 = 5.5;
    tri1->y1 = 9.9;
    tri1->x2 = -1.3;
    tri1->y2 = 0.4;
    tri1->x3 = -3.6;
    tri1->y3 = -10;
    shapes[2] = tri1;

    sq1->type = 3;
    sq1->x = 4;
    sq1->y = 2;
    sq1->side = 5;
    shapes[3] = sq1;

    rect1->type = 4;
    rect1->x = -6;
    rect1->y = 1.5;
    rect1->height = 20;
    rect1->width = 3;
    shapes[4] = rect1;

    const char *names[] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    for (int i = 0; i < COUNT; i++)
    {
        int type = *(int*)shapes[i];
        printf("%s (a value of 0 means not applicable)\n", names[type]);
        printf("  Area:                 %.2f\n", calculateProperty(shapes[i], 1));
        printf("  Perimeter/Length:     %.2f\n", calculateProperty(shapes[i], 2));
        printf("  Distance from origin: %.2f\n", calculateProperty(shapes[i], 3));
        printf("\n");
    }

    for (int i = 0; i < COUNT; i++)
        free(shapes[i]);

    return 0;
}