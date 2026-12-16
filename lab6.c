#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N1 5
#define E1 4
#define N2 4
#define E2 3

#if E1 < 1 || E1 > N1 * (N1 - 1) / 2 || E2 < 1 || E2 > N2 * (N2 - 1) / 2
#error "Invalid edge count"
#endif

// Строки хранятся подряд. cols задаёт ширину одной строки.
#define CELL(a, cols, i, j) ((a)[(i) * (cols) + (j)])

void generate(int n, int edges, int a[], int incidence[]) {
    int k = 0;
    while (k < edges) {
        int u = rand() % n;
        int v = rand() % n;
        if (u == v || CELL(a, n, u, v)) continue;

        CELL(a, n, u, v) = CELL(a, n, v, u) = 1;
        // Столбец k отмечает две вершины, соединённые ребром.
        CELL(incidence, edges, u, k) = CELL(incidence, edges, v, k) = 1;
        k++;
    }
}

// Для матрицы целиком передаём NULL. Маска нужна для матриц смежности.
void print_matrix(int rows, int cols, const int a[], const int active[]) {
    int count = 0;
    for (int i = 0; i < rows; i++) {
        if (active == NULL || active[i]) count++;
    }
    if (count == 0) {
        puts("Граф без вершин.");
        return;
    }

    printf("   ");
    for (int j = 0; j < cols; j++) {
        if (active == NULL || active[j]) printf("%3d", j + 1);
    }
    puts("");

    for (int i = 0; i < rows; i++) {
        if (active != NULL && !active[i]) continue;
        printf("%3d", i + 1);
        for (int j = 0; j < cols; j++) {
            if (active == NULL || active[j]) printf("%3d", CELL(a, cols, i, j));
        }
        puts("");
    }
}

int read_vertex(const char *prompt) {
    int v;
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        int input = scanf("%d", &v);
        if (input == EOF) exit(0);
        if (input == 1 && v >= 1 && v <= N1) return v - 1;
        if (input == 0) scanf("%*s");
        printf("Введи номер вершины от 1 до %d.\n", N1);
    }
}

void merge(const int a[], int u, int v, int keep_edge_as_loop) {
    enum { size = N1 + 1 };
    int result[size * size] = {0};
    int active[size] = {0};

    for (int i = 0; i < N1; i++) {
        if (i == u || i == v) continue;
        active[i] = 1;
        for (int j = 0; j < N1; j++) {
            CELL(result, size, i, j) = CELL(a, N1, i, j);
        }
        int edge = CELL(a, N1, i, u) || CELL(a, N1, i, v);
        CELL(result, size, i, N1) = CELL(result, size, N1, i) = edge;
    }

    // При отождествлении ребро между u и v тоже становится петлёй.
    CELL(result, size, N1, N1) =
        CELL(a, N1, u, u) || CELL(a, N1, v, v) ||
        (keep_edge_as_loop && CELL(a, N1, u, v));
    active[N1] = 1;
    print_matrix(size, size, result, active);
}

void split(const int a[], int v) {
    enum { size = N1 + 2 };
    int result[size * size] = {0};
    int active[size] = {0};

    // Каждого соседа соединяем с обеими новыми вершинами.
    for (int i = 0; i < N1; i++) {
        if (i == v) continue;
        active[i] = 1;
        for (int j = 0; j < N1; j++) {
            CELL(result, size, i, j) = CELL(a, N1, i, j);
        }
        int edge = CELL(a, N1, i, v);
        CELL(result, size, i, N1) = CELL(result, size, N1, i) = edge;
        CELL(result, size, i, N1 + 1) = CELL(result, size, N1 + 1, i) = edge;
    }
    CELL(result, size, N1, N1 + 1) = CELL(result, size, N1 + 1, N1) = 1;
    active[N1] = active[N1 + 1] = 1;
    print_matrix(size, size, result, active);
}

void binary_operations(const int a[], const int b[]) {
    enum {
        larger = (N1 > N2) ? N1 : N2,
        smaller = (N1 < N2) ? N1 : N2
    };
    int united[larger * larger];
    int intersection[smaller * smaller];
    int ring_sum[larger * larger];
    int ring_active[larger];

    for (int i = 0; i < larger; i++) {
        ring_active[i] = 0;
        for (int j = 0; j < larger; j++) {
            // Если вершины нет в графе, ребра к ней тоже нет.
            int edge1 = i < N1 && j < N1 && CELL(a, N1, i, j);
            int edge2 = i < N2 && j < N2 && CELL(b, N2, i, j);
            CELL(united, larger, i, j) = edge1 || edge2;
            if (i < smaller && j < smaller) {
                CELL(intersection, smaller, i, j) = edge1 && edge2;
            }
            CELL(ring_sum, larger, i, j) = edge1 != edge2;
            if (edge1 != edge2) ring_active[i] = 1;
        }
    }

    puts("\nОбъединение");
    print_matrix(larger, larger, united, NULL);
    puts("\nПересечение");
    print_matrix(smaller, smaller, intersection, NULL);
    puts("\nКольцевая сумма");
    print_matrix(larger, larger, ring_sum, ring_active);
}

int main(void) {
    srand(time(NULL));

    int m1[N1 * N1] = {0};
    int m2[N2 * N2] = {0};
    int i1[N1 * E1] = {0};
    int i2[N2 * E2] = {0};

    generate(N1, E1, m1, i1);
    generate(N2, E2, m2, i2);

    puts("Задание 1. Матрицы инцидентности");
    printf("\nГраф G1 (%d x %d)\n", N1, E1);
    print_matrix(N1, E1, i1, NULL);
    printf("\nГраф G2 (%d x %d)\n", N2, E2);
    print_matrix(N2, E2, i2, NULL);

    puts("\nМатрица смежности M1");
    print_matrix(N1, N1, m1, NULL);
    puts("\nМатрица смежности M2");
    print_matrix(N2, N2, m2, NULL);

    puts("\nЗадание 2. Отождествление вершин G1");
    int u = read_vertex("Первая вершина: ");
    int v = read_vertex("Вторая вершина: ");
    while (u == v) {
        v = read_vertex("Введи другую вторую вершину: ");
    }
    merge(m1, u, v, 1);

    puts("\nСтягивание ребра G1");
    while (1) {
        u = read_vertex("Первый конец ребра: ");
        v = read_vertex("Второй конец ребра: ");
        if (u != v && CELL(m1, N1, u, v)) break;
        puts("Между этими вершинами нет ребра.");
    }
    merge(m1, u, v, 0);

    puts("\nРасщепление вершины G1");
    v = read_vertex("Номер вершины: ");
    split(m1, v);

    puts("\nЗадание 3. Бинарные операции");
    binary_operations(m1, m2);
    return 0;
}
