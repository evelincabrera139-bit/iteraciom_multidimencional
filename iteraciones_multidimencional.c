#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int numAlumnos;

    // Mensaje de bienvenida
    printf("====================================================\n");
    printf("       SISTEMA DE CALIFICACIONES - PARCIALES        \n");
    printf("====================================================\n");

    // Solicitar cantidad de alumnos
    printf("Ingrese la cantidad de alumnos: ");
    scanf("%d", &numAlumnos);
    getchar(); // Limpiar buffer

    // Crear matriz dinámica [3 parciales][numAlumnos]
    int **calificaciones = (int **)malloc(3 * sizeof(int *));
    for (int i = 0; i < 3; i++) {
        calificaciones[i] = (int *)malloc(numAlumnos * sizeof(int));
    }

    // Arreglos para nombre y grupo de cada alumno
    char **nombres = (char **)malloc(numAlumnos * sizeof(char *));
    char **grupos  = (char **)malloc(numAlumnos * sizeof(char *));
    for (int i = 0; i < numAlumnos; i++) {
        nombres[i] = (char *)malloc(100 * sizeof(char));
        grupos[i]  = (char *)malloc(50  * sizeof(char));
    }

    // -------------------------------------------------------
    // Llenado de datos por alumno
    // -------------------------------------------------------
    for (int i = 0; i < numAlumnos; i++) {
        printf("\n--- Alumno %d ---\n", i + 1);

        printf("  Nombre: ");
        fgets(nombres[i], 100, stdin);
        nombres[i][strcspn(nombres[i], "\n")] = '\0';

        printf("  Grupo: ");
        fgets(grupos[i], 50, stdin);
        grupos[i][strcspn(grupos[i], "\n")] = '\0';

        for (int j = 0; j < 3; j++) {
            printf("  Calificacion Parcial %d: ", j + 1);
            scanf("%d", &calificaciones[j][i]);
            getchar();
        }
    }

    // -------------------------------------------------------
    // Calcular promedio por alumno (columna)
    // -------------------------------------------------------
    float *promedioAlumno = (float *)malloc(numAlumnos * sizeof(float));
    for (int i = 0; i < numAlumnos; i++) {
        int suma = 0;
        for (int j = 0; j < 3; j++) suma += calificaciones[j][i];
        promedioAlumno[i] = suma / 3.0f;
    }

    // Calcular promedio por parcial (fila)
    float promedioParcial[3] = {0.0f, 0.0f, 0.0f};
    for (int j = 0; j < 3; j++) {
        int suma = 0;
        for (int i = 0; i < numAlumnos; i++) suma += calificaciones[j][i];
        promedioParcial[j] = suma / (float)numAlumnos;
    }

    // -------------------------------------------------------
    // Imprimir tabla con formato igual a la imagen
    //
    //                  | Alumno 1 | Alumno 2 | ... | Promedio Parcial
    //  Parcial 1        |    8     |   10     | ... |     7.25
    //  Parcial 2        |    9     |    9     | ... |     7.5
    //  Parcial 3        |   10     |    8     | ... |     8.75
    //  -------------------------------------------------------
    //  Promedio Alumno  |    9     |    9     | ... |
    // -------------------------------------------------------

    int colW = 12; // ancho de columna de cada alumno
    int totalAncho = 20 + (colW * numAlumnos) + 18;

    printf("\n");

    // Línea superior
    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    // Encabezado
    printf("%-20s", "");
    for (int i = 0; i < numAlumnos; i++) {
        char enc[20];
        snprintf(enc, sizeof(enc), "Alumno %d", i + 1);
        printf("%-*s", colW, enc);
    }
    printf("%-18s\n", "Promedio Parcial");

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    // Filas de parciales
    const char *parcialNombre[] = {"Parcial 1", "Parcial 2", "Parcial 3"};
    for (int j = 0; j < 3; j++) {
        printf("%-20s", parcialNombre[j]);
        for (int i = 0; i < numAlumnos; i++) {
            printf("%-*d", colW, calificaciones[j][i]);
        }
        printf("%-18.2f\n", promedioParcial[j]);
    }

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    // Fila de promedio por alumno
    printf("%-20s", "Promedio Alumno");
    for (int i = 0; i < numAlumnos; i++) {
        if (promedioAlumno[i] == (int)promedioAlumno[i]) {
            printf("%-*d", colW, (int)promedioAlumno[i]);
        } else {
            // Mostrar con suficientes decimales (como 6.33333333)
            printf("%-*.8g", colW, (double)promedioAlumno[i]);
        }
    }
    printf("\n");

    for (int k = 0; k < totalAncho; k++) printf("-");
    printf("\n");

    // -------------------------------------------------------
    // Liberar memoria
    // -------------------------------------------------------
    for (int i = 0; i < 3; i++) free(calificaciones[i]);
    free(calificaciones);
    for (int i = 0; i < numAlumnos; i++) {
        free(nombres[i]);
        free(grupos[i]);
    }
    free(nombres);
    free(grupos);
    free(promedioAlumno);

    return 0;
}
