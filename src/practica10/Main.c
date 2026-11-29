#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SENSORS 2

extern void set_bit(unsigned char *value, unsigned char bit);
extern unsigned char get_bit(unsigned char value, unsigned char bit);

void update_temp(int *temps);
void update_flags(int *temps, int *last_temps, unsigned char *flags);
void print_flags(unsigned char flag);

int main(void)
{
    srand(time(NULL));

    unsigned char banderas[SENSORS] = {0, 0};

    int ultima_lectura[SENSORS] = {25, 25};
    int tem_sensores[SENSORS] = {25, 25};

    int opcion;

    do
    {
        printf("\n");

        printf("SENSOR 1:  ~ %d °C   ", tem_sensores[0]);
        print_flags(banderas[0]);

        printf("\n");

        printf("SENSOR 2:  ~ %d °C   ", tem_sensores[1]);
        print_flags(banderas[1]);

        printf("\n\n");

        printf("[1] Actualizar\n");
        printf("[2] Salir\n");

        printf("\nSeleccionar opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1)
        {
            update_temp(tem_sensores);
            update_flags(tem_sensores, ultima_lectura, banderas);
        }
        else if (opcion == 2)
        {
            printf("\nSaliendo del programa...\n");
        }
        else
        {
            printf("\nOpcion no valida.\n");
        }

    } while (opcion != 2);

    return 0;
}

void update_temp(int *temps)
{
    int i;
    int cambio;

    for (i = 0; i < SENSORS; i++)
    {
        cambio = rand() % 7 - 3;
        temps[i] += cambio;
    }
}

void update_flags(int *temps, int *last_temps, unsigned char *flags)
{
    int i;
    int diferencia;

    for (i = 0; i < SENSORS; i++)
    {
        diferencia = temps[i] - last_temps[i];

        flags[i] = 0;

        if (diferencia > 0)
        {
            set_bit(&flags[i], 7);
        }
        else if (diferencia < 0)
        {
            set_bit(&flags[i], 6);
        }

        if (abs(diferencia) > 2)
        {
            set_bit(&flags[i], 5);
        }
        else if (abs(diferencia) == 2)
        {
            set_bit(&flags[i], 4);
        }
        else if (abs(diferencia) == 1)
        {
            set_bit(&flags[i], 3);
        }
        else
        {
            set_bit(&flags[i], 2);
        }

        last_temps[i] = temps[i];
    }
}

void print_flags(unsigned char flag)
{
    int cantidad = 0;

    if (get_bit(flag, 2) == 1)
    {
        printf("-");
        return;
    }

    if (get_bit(flag, 3) == 1)
    {
        cantidad = 1;
    }
    else if (get_bit(flag, 4) == 1)
    {
        cantidad = 2;
    }
    else if (get_bit(flag, 5) == 1)
    {
        cantidad = 3;
    }

    if (get_bit(flag, 7) == 1)
    {
        while (cantidad > 0)
        {
            printf(">");
            cantidad--;
        }
    }
    else if (get_bit(flag, 6) == 1)
    {
        while (cantidad > 0)
        {
            printf("<");
            cantidad--;
        }
    }
}