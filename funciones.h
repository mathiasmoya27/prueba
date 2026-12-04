float validarFloatRango(float a, float b);
void leerCadena(char *cadena, int n);
void mostrarDinero(int centavos);
void venderPasaje(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                  int preciosBase[][41], int descuentos[][41], int pagos[][41],
                  char nombres[][41][50], int pasajeros[][3], int *totalCobrado);
void mostrarAsientos(int horarioActual, int vendidos[][41], char horarios[][10]);
void consultarAsiento(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                      int preciosBase[][41], int descuentos[][41], int pagos[][41],
                      char nombres[][41][50], char horarios[][10]);
void devolverPasaje(int horarioActual, int vendidos[][41], int destinos[][41], int tipos[][41],
                    int preciosBase[][41], int descuentos[][41], int pagos[][41],
                    char nombres[][41][50], int pasajeros[][3], int *totalDevuelto);
void mostrarResumen(int horarioActual, int vendidos[][41], char horarios[][10],
                    int pasajeros[][3], int totalCobrado, int totalDevuelto);