#include <stdio.h>
#include "funciones.h"

int main (int argc, char *argv[]) {
    int vendidos[6][41];
    int destinos[6][41];
    int tipos[6][41];
    int preciosBase[6][41];
    int descuentos[6][41];
    int pagos[6][41];
    char nombres[6][41][50];
    int pasajeros[6][3];
    int horariosVisitados[6];
    char horarios[6][10] = {"05:00","08:00","11:00","14:00","17:00","20:00"};
    int totalCobrado = 0, totalDevuelto = 0, horarioActual = 0, opc, nuevoHorario;

    for (int i = 0; i < 6; i++)
    {
        horariosVisitados[i] = 0;
        for (int j = 0; j < 41; j++)
        {
            vendidos[i][j] = 0;
            destinos[i][j] = 0;
            tipos[i][j] = 0;
            preciosBase[i][j] = 0;
            descuentos[i][j] = 0;
            pagos[i][j] = 0;
            nombres[i][j][0] = '\0';
        }
        for (int j = 0; j < 3; j++)
        {
            pasajeros[i][j] = 0;
        }
    }
    horariosVisitados[0] = 1;

    while (1)
    {
        printf("\nCooperativa de buses - salida %s\n",horarios[horarioActual]);
        printf("1.Vender pasaje\n");
        printf("2.Mostrar asientos\n");
        printf("3.Consultar asiento\n");
        printf("4.Devolver pasaje\n");
        printf("5.Mostrar resumen\n");
        printf("6.Seleccionar horario\n");
        printf("7.Completar dia\n");
        printf(">> ");
        opc = (int)validarFloatRango(1,7);

        switch (opc)
        {
        case 1:
            venderPasaje(horarioActual,vendidos,destinos,tipos,preciosBase,descuentos,pagos,
                         nombres,pasajeros,&totalCobrado);
            break;
        case 2:
            mostrarAsientos(horarioActual,vendidos,horarios);
            break;
        case 3:
            consultarAsiento(horarioActual,vendidos,destinos,tipos,preciosBase,descuentos,
                             pagos,nombres,horarios);
            break;
        case 4:
            devolverPasaje(horarioActual,vendidos,destinos,tipos,preciosBase,descuentos,
                           pagos,nombres,pasajeros,&totalDevuelto);
            break;
        case 5:
            mostrarResumen(horarioActual,vendidos,horarios,pasajeros,totalCobrado,totalDevuelto);
            break;
        case 6:
            printf("Seleccione horario:\n");
            for (int i = 0; i < 6; i++)
            {
                printf("%d.%s\n",i + 1,horarios[i]);
            }
            printf(">> ");
            nuevoHorario = (int)validarFloatRango(1,6);
            if (nuevoHorario == -1)
            {
                printf("No existe la opcion. Regreso al menu.\n");
                break;
            }
            horarioActual = nuevoHorario - 1;
            horariosVisitados[horarioActual] = 1;
            printf("Horario activo: %s\n",horarios[horarioActual]);
            break;
        case 7:
        {
            int todosVisitados = 1;
            for (int i = 0; i < 6; i++)
            {
                if (horariosVisitados[i] == 0)
                {
                    todosVisitados = 0;
                }
            }
            if (todosVisitados == 0 || horarioActual != 5)
            {
                printf("Error: visite las seis salidas y seleccione la salida 20:00 antes de completar el dia\n");
                break;
            }
            printf("Ultima salida completada. Dia cerrado.\n");
            mostrarResumen(horarioActual,vendidos,horarios,pasajeros,totalCobrado,totalDevuelto);
            printf("El programa termina. Al ejecutarlo nuevamente, el dia inicia desde cero.\n");
            return 0;
        }
        default:
            printf("No existe la opcion\n");
            break;
        }
    }

    return 0;
}