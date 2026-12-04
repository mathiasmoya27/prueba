#include <stdio.h>
#include <string.h>
#include "funciones.h"

float validarFloatRango(float a, float b){
    float num = -1;
    int val;
    int caracter;
    val = scanf("%f",&num);
    while((caracter = getchar()) != '\n' && caracter != EOF);
    if (val != 1 || num != num || num < a || num > b || num != (int)num)
    {
        printf("Error: el valor ingresado es incorrecto\n");
        return -1;
    }
    return num;
}

void leerCadena(char *cadena, int n){
    if (fgets(cadena,n,stdin) == NULL)
    {
        cadena[0] = '\0';
        return;
    }
    int len = strlen(cadena);
    if (len > 0 && cadena[len - 1] == '\n')
    {
        cadena[len - 1] = '\0';
    }
    else
    {
        int caracter;
        while((caracter = getchar()) != '\n' && caracter != EOF);
    }
}

void mostrarDinero(int centavos){
    printf("$%d.%02d",centavos / 100,centavos % 100);
}

void venderPasaje(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                  int preciosBase[][41], int descuentos[][41], int pagos[][41],
                  char nombres[][41][50], int pasajeros[][3], int *totalCobrado){
    char nombre[50];
    int destino, tipo, asiento = 0, precio = 0, descuento = 0, pago = 0;

    printf("Nombre del pasajero: ");
    leerCadena(nombre,50);
    if (nombre[0] == '\0')
    {
        printf("Error: el nombre no puede estar vacio\n");
        return;
    }
    printf("Destino: 1.Ambato 2.Riobamba 3.Cuenca\n>> ");
    destino = (int)validarFloatRango(1,3);
    if (destino == -1)
    {
        return;
    }
    printf("Tipo: 1.Adulto/Niño 2.Estudiante 3.Tercera edad 4.Menor de 3 años sin asiento 5.Menor de 3 años con asiento\n>> ");
    tipo = (int)validarFloatRango(1,5);
    if (tipo == -1)
    {
        return;
    }
    if (tipo == 4)
    {
        pasajeros[horarioActual][destino - 1]++;
        printf("Pasajero registrado en brazos. Precio del pasaje: ");
        mostrarDinero(0);
        printf(" Descuento: ");
        mostrarDinero(0);
        printf(" Total pagado: ");
        mostrarDinero(0);
        printf("\nNo ocupa asiento.\n");
        return;
    }

    printf("Numero de asiento (1-40): ");
    asiento = (int)validarFloatRango(1,40);
    if (asiento == -1)
    {
        printf("No existe la opcion: el asiento no existe. Regreso al menu.\n");
        return;
    }
    if (asiento == 1 || asiento == 2)
    {
        printf("Error: el asiento %d no esta disponible para la venta\n",asiento);
        return;
    }
    if (vendidos[horarioActual][asiento] == 1)
    {
        printf("Error: el asiento ya fue vendido\n");
        return;
    }

    if (destino == 1)
    {
        precio = 450;
    }
    else if (destino == 2)
    {
        precio = 600;
    }
    else
    {
        precio = 1200;
    }

    if (tipo == 2)
    {
        descuento = precio * 30 / 100;
    }
    else if (tipo == 3)
    {
        descuento = precio / 2;
    }
    pago = precio - descuento;

    vendidos[horarioActual][asiento] = 1;
    destinos[horarioActual][asiento] = destino;
    tipos[horarioActual][asiento] = tipo;
    preciosBase[horarioActual][asiento] = precio;
    descuentos[horarioActual][asiento] = descuento;
    pagos[horarioActual][asiento] = pago;
    strcpy(nombres[horarioActual][asiento],nombre);
    pasajeros[horarioActual][destino - 1]++;
    *totalCobrado += pago;

    printf("Pasaje vendido. Precio: ");
    mostrarDinero(precio);
    printf(" Descuento: ");
    mostrarDinero(descuento);
    printf(" Total pagado: ");
    mostrarDinero(pago);
    printf("\n");
}

void mostrarAsientos(int horarioActual, int vendidos[][41], char horarios[][10]){
    int libres = 0;
    int ocupados = 0;
    printf("Asientos para la salida %s\n",horarios[horarioActual]);
    for (int i = 1; i <= 40; i++)
    {
        if (i == 1 || i == 2)
        {
            printf("Asiento %d: No disponible\n",i);
        }
        else if (vendidos[horarioActual][i] == 1)
        {
            printf("Asiento %d: Vendido\n",i);
            ocupados++;
        }
        else
        {
            printf("Asiento %d: Disponible\n",i);
            libres++;
        }
    }
    printf("Asientos vendidos: %d de 38\n",ocupados);
    printf("Asientos libres: %d de 38\n",libres);
    printf("Ocupacion: %.2f%%\n",ocupados * 100.0 / 38);
}

void consultarAsiento(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                      int preciosBase[][41], int descuentos[][41], int pagos[][41],
                      char nombres[][41][50], char horarios[][10]){
    int asiento;
    printf("Numero de asiento a consultar (1-40): ");
    asiento = (int)validarFloatRango(1,40);
    if (asiento == -1)
    {
        printf("No existe la opcion: el asiento no existe. Regreso al menu.\n");
        return;
    }
    printf("Salida: %s\n",horarios[horarioActual]);
    if (asiento == 1 || asiento == 2)
    {
        printf("El asiento %d no se vende.\n",asiento);
        return;
    }
    if (vendidos[horarioActual][asiento] == 0)
    {
        printf("El asiento %d esta disponible.\n",asiento);
        return;
    }

    printf("Asiento vendido a: %s\n",nombres[horarioActual][asiento]);
    if (destinos[horarioActual][asiento] == 1)
    {
        printf("Destino: Ambato\n");
    }
    else if (destinos[horarioActual][asiento] == 2)
    {
        printf("Destino: Riobamba\n");
    }
    else
    {
        printf("Destino: Cuenca\n");
    }
    if (tipos[horarioActual][asiento] == 1)
    {
        printf("Tarifa: Completa\n");
    }
    else if (tipos[horarioActual][asiento] == 2)
    {
        printf("Tarifa: Estudiante\n");
    }
    else if (tipos[horarioActual][asiento] == 3)
    {
        printf("Tarifa: Tercera edad\n");
    }
    else
    {
        printf("Tarifa: Menor de 3 anos con asiento\n");
    }
    printf("Precio del pasaje: ");
    mostrarDinero(preciosBase[horarioActual][asiento]);
    printf(" Descuento: ");
    mostrarDinero(descuentos[horarioActual][asiento]);
    printf(" Total pagado: ");
    mostrarDinero(pagos[horarioActual][asiento]);
    printf("\n");
}

void devolverPasaje(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                    int preciosBase[][41], int descuentos[][41], int pagos[][41],
                    char nombres[][41][50], int pasajeros[][3], int *totalDevuelto){
    char nombre[50];
    int asiento, reembolso, retencion, destino;
    printf("Numero de asiento (1-40): ");
    asiento = (int)validarFloatRango(1,40);
    if (asiento == -1)
    {
        printf("No existe la opcion: el asiento no existe. Regreso al menu.\n");
        return;
    }
    if (asiento == 1 || asiento == 2 || vendidos[horarioActual][asiento] == 0)
    {
        printf("Error: no existe un pasaje vendido en ese asiento\n");
        return;
    }
    printf("Nombre de la persona registrada: ");
    leerCadena(nombre,50);
    if (strcmp(nombre,nombres[horarioActual][asiento]) != 0)
    {
        printf("Error: el pasaje no esta registrado a esa persona\n");
        return;
    }

    reembolso = (pagos[horarioActual][asiento] * 90 + 50) / 100;
    retencion = pagos[horarioActual][asiento] - reembolso;
    destino = destinos[horarioActual][asiento];
    pasajeros[horarioActual][destino - 1]--;
    *totalDevuelto += reembolso;
    printf("Reembolso al pasajero: ");
    mostrarDinero(reembolso);
    printf(" Retencion de la cooperativa (10%%): ");
    mostrarDinero(retencion);
    printf("\n");

    vendidos[horarioActual][asiento] = 0;
    destinos[horarioActual][asiento] = 0;
    tipos[horarioActual][asiento] = 0;
    preciosBase[horarioActual][asiento] = 0;
    descuentos[horarioActual][asiento] = 0;
    pagos[horarioActual][asiento] = 0;
    nombres[horarioActual][asiento][0] = '\0';
    printf("Asiento liberado para una nueva venta\n");
}

void mostrarResumen(int horarioActual, int vendidos[][41], char horarios[][10],
                    int pasajeros[][3], int totalCobrado, int totalDevuelto){
    int totalPasajeros[3] = {0,0,0};
    int vendidosBus, libresBus;
    printf("\nResumen de caja del dia\n");
    printf("Total cobrado: ");
    mostrarDinero(totalCobrado);
    printf("\nTotal devuelto: ");
    mostrarDinero(totalDevuelto);
    printf("\nSaldo en caja: ");
    mostrarDinero(totalCobrado - totalDevuelto);
    printf("\n\nPasajeros por destino en el dia\n");
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            totalPasajeros[j] += pasajeros[i][j];
        }
    }
    printf("Ambato: %d\n",totalPasajeros[0]);
    printf("Riobamba: %d\n",totalPasajeros[1]);
    printf("Cuenca: %d\n",totalPasajeros[2]);
    printf("\nOcupacion por salida (38 asientos disponibles)\n");
    for (int i = 0; i < 6; i++)
    {
        vendidosBus = 0;
        for (int j = 3; j <= 40; j++)
        {
            if (vendidos[i][j] == 1)
            {
                vendidosBus++;
            }
        }
        libresBus = 38 - vendidosBus;
        printf("%s: %d vendidos, %d libres, %.2f%%\n",
               horarios[i],vendidosBus,libresBus,vendidosBus * 100.0 / 38);
    }
    vendidosBus = 0;
    for (int i = 3; i <= 40; i++)
    {
        if (vendidos[horarioActual][i] == 1)
        {
            vendidosBus++;
        }
    }
    libresBus = 38 - vendidosBus;
    printf("\nSalida actual %s: %d asientos vendidos, %d libres, ocupacion %.2f%%\n",
           horarios[horarioActual],vendidosBus,libresBus,vendidosBus * 100.0 / 38);
}