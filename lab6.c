#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 5
#define SIZE (N + 2)

int generate(int a[SIZE][SIZE]) {
    int edges = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            a[i][j] = a[j][i] = rand() % 2;
            edges += a[i][j];
        }
    }
    return edges;
}

void print_matrix(int a[SIZE][SIZE], int active[SIZE]) {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        count += active[i];
    }
    if (count == 0) {
        puts("Граф без вершин.");
        return;
    }

    printf("   ");
    for (int i = 0; i < SIZE; i++) {
        if (active[i]) printf("%3d", i + 1);
    }
    puts("");

    for (int i = 0; i < SIZE; i++) {
        if (!active[i]) continue;
        printf("%3d", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (active[j]) printf("%3d", a[i][j]);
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
        if (input == 1 && v >= 1 && v <= N) return v - 1;
        if (input == 0) scanf("%*s");
        printf("Введи номер вершины от 1 до %d.\n", N);
    }
}

void merge(int a[SIZE][SIZE], int u, int v) {
    int result[SIZE][SIZE];
    int active[SIZE] = {0};
    memcpy(result, a, sizeof result);

    // Строки и столбцы удалённых вершин скрываем при выводе.
    for (int i = 0; i < N; i++) {
        if (i == u || i == v) continue;
        active[i] = 1;
        result[i][N] = result[N][i] = a[i][u] || a[i][v];
    }
    active[N] = 1;
    print_matrix(result, active);
}

void split(int a[SIZE][SIZE], int v) {
    int result[SIZE][SIZE];
    int active[SIZE] = {0};
    memcpy(result, a, sizeof result);

    // Соседей по очереди передаём двум новым вершинам.
    int next = N;
    for (int i = 0; i < N; i++) {
        if (i == v) continue;
        active[i] = 1;
        if (a[i][v]) {
            result[i][next] = result[next][i] = 1;
            next = (next == N) ? N + 1 : N;
        }
    }
    result[N][N + 1] = result[N + 1][N] = 1;
    active[N] = active[N + 1] = 1;
    print_matrix(result, active);
}

void binary_operations(int a[SIZE][SIZE], int b[SIZE][SIZE], int active[SIZE]) {
    int united[SIZE][SIZE] = {0};
    int intersection[SIZE][SIZE] = {0};
    int ring_sum[SIZE][SIZE] = {0};
    int ring_active[SIZE] = {0};

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            united[i][j] = a[i][j] || b[i][j];
            intersection[i][j] = a[i][j] && b[i][j];
            ring_sum[i][j] = a[i][j] != b[i][j];
            if (ring_sum[i][j]) ring_active[i] = 1;
        }
    }

    puts("\nОбъединение");
    print_matrix(united, active);
    puts("\nПересечение");
    print_matrix(intersection, active);
    puts("\nКольцевая сумма");
    print_matrix(ring_sum, ring_active);
}

int main(void) {
    srand(time(NULL));

    int m1[SIZE][SIZE] = {0};
    int m2[SIZE][SIZE] = {0};
    int active[SIZE] = {0};
    for (int i = 0; i < N; i++) active[i] = 1;

    // В G1 нужно хотя бы одно ребро для стягивания.
    while (generate(m1) == 0) {}
    generate(m2);

    puts("Задание 1. Матрица M1");
    print_matrix(m1, active);
    puts("\nМатрица M2");
    print_matrix(m2, active);

    puts("\nЗадание 2. Отождествление вершин G1");
    int u = read_vertex("Первая вершина: ");
    int v = read_vertex("Вторая вершина: ");
    while (u == v) {
        v = read_vertex("Введи другую вторую вершину: ");
    }
    merge(m1, u, v);

    puts("\nСтягивание ребра G1");
    while (1) {
        u = read_vertex("Первый конец ребра: ");
        v = read_vertex("Второй конец ребра: ");
        if (m1[u][v]) break;
        puts("Между этими вершинами нет ребра.");
    }
    merge(m1, u, v);

    puts("\nРасщепление вершины G1");
    v = read_vertex("Номер вершины: ");
    split(m1, v);

    puts("\nЗадание 3. Бинарные операции");
    binary_operations(m1, m2, active);
    return 0;
}
