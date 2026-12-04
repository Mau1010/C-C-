#include <allegro.h>
# include <stdlib.h>
// Define el tamaño de la pantalla
#define ANCHO 800
#define ALTO 600

// Define la estructura Point
struct Point
{
    int x, y;
};

// Función para encontrar la orientación
int orientation(struct Point p, struct Point q, struct Point r)
{
    int val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    // 0 si son colineales
    if (val == 0) return 0;
    // 1 horario
    // 2 antihorario
    return (val > 0) ? 1 : 2;
}

// Función para dibujar todos los puntos
void drawPoints(struct Point points[], int n, BITMAP *buffer)
{
    for (int i = 0; i < n; i++)
    {
        circlefill(buffer, points[i].x, points[i].y, 5, makecol(255, 255, 255));
    }
}

// Función para dibujar la línea actual que se está evaluando
void drawCurrentLine(struct Point p, struct Point q, BITMAP *buffer, int color)
{
    line(buffer, p.x, p.y, q.x, q.y, color);
}

// Función principal de Convex Hull con animación
void convexHullAnimation(struct Point points[], int n, BITMAP *buffer)
{
    // Si hay menos de 3 nodos no se puede hacer una figura envolvente convexa
    if (n < 3) return;

    struct Point hull[n];
    int hull_size = 0;

    // Encontrar el punto más a la izquierda
    int l = 0;
    for (int i = 1; i < n; i++)
    {
        if (points[i].x < points[l].x)
            l = i;
    }

    int p = l, q;

    // Limpiar el buffer
    clear_bitmap(buffer);

    // Dibujar todos los puntos
    drawPoints(points, n, buffer);

    // Mostrar el buffer en pantalla
    blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
    rest(1000);

    do
    {
        hull[hull_size++] = points[p];
        // siguiente punto
        q = (p + 1) % n;

        // Limpiar y redibujar puntos base
        clear_bitmap(buffer);
        drawPoints(points, n, buffer);

        // Dibujar la línea desde el punto actual al candidato
        drawCurrentLine(points[p], points[q], buffer, makecol(255, 0, 0));

        // Mostrar en pantalla
        blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
        rest(500);

        for (int i = 0; i < n; i++)
        {
            // Para evitar comparar un punto consigo mismo o con el candidato actual.
            if (i != p && i != q)
            {
                // Limpiar y redibujar
                clear_bitmap(buffer);
                drawPoints(points, n, buffer);

                // Dibujar línea actual
                drawCurrentLine(points[p], points[q], buffer, makecol(255, 0, 0));

                // Dibujar línea que se está evaluando
                drawCurrentLine(points[p], points[i], buffer, makecol(0, 255, 0));

                // Mostrar en pantalla
                blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
                rest(300);

                if (orientation(points[p], points[i], points[q]) == 2)
                {
                    q = i;

                    // Redibujar con nuevo candidato
                    clear_bitmap(buffer);
                    drawPoints(points, n, buffer);
                    drawCurrentLine(points[p], points[q], buffer, makecol(255, 0, 0));
                    blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
                    rest(500);
                }
            }
        }

        // Dibujar la línea definitiva que forma parte del hull
        clear_bitmap(buffer);
        drawPoints(points, n, buffer);

        // Dibujar todas las líneas del hull encontradas hasta ahora
        for (int i = 1; i < hull_size; i++)
        {
            line(buffer, hull[i-1].x, hull[i-1].y, hull[i].x, hull[i].y, makecol(0, 255, 255));
        }

        // Dibujar la nueva línea del hull
        line(buffer, hull[hull_size-1].x, hull[hull_size-1].y, points[q].x, points[q].y, makecol(0, 255, 255));

        blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
        rest(1000);

        p = q;

    } while (p != l);

    // Dibujar el polígono completo al final
    clear_bitmap(buffer);
    drawPoints(points, n, buffer);

    for (int i = 0; i < hull_size; i++)
    {
        int next = (i + 1) % hull_size;
        line(buffer, hull[i].x, hull[i].y, hull[next].x, hull[next].y, makecol(0, 255, 0));
    }

    blit(buffer, screen, 0, 0, 0, 0, ANCHO, ALTO);
}

int main()
{
    // Inicializar Allegro
    allegro_init();
    install_keyboard();
    set_color_depth(32);
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, ANCHO, ALTO, 0, 0);

    // Crear buffer para dibujar
    BITMAP *buffer = create_bitmap(ANCHO, ALTO);

    // Definir los puntos
    struct Point points[] = {
        {100, 300}, {200, 200}, {150, 150}, {250, 180},
        {350, 100}, {120, 400}, {400, 300}, {300, 250},
        {180, 350}, {280, 320}
    };

    int n = sizeof(points) / sizeof(points[0]);

    // Ejecutar la animación
    convexHullAnimation(points, n, buffer);

    // Esperar a que se presione una tecla
    readkey();

    // Liberar memoria y salir
    destroy_bitmap(buffer);
    allegro_exit();
    return 0;
}
END_OF_MAIN()
