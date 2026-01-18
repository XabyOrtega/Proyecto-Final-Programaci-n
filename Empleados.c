#include <stdio.h>
#include <string.h>

#define MaxEmpleados 100
#define MaxCodigo 16
#define MaxNombre 50
#define MaxCargo 50
#define Archivo "empleados.csv"
#define ValorHoraExtra 5.0

typedef struct {
    char CodigoTrabajador[MaxCodigo];
    char NombreTrabajador[MaxNombre];
    char CargoTrabajador[MaxCargo];
    float SueldoBase;
    int HorasExtra;
} Trabajador;

Trabajador Trabajadores[MaxEmpleados];
int TotalTrabajadores = 0;

void LimpiarBuffer() {
    while (getchar() != '\n');
}

float CalcularSueldoTotal(Trabajador T) {
    return T.SueldoBase + (T.HorasExtra * ValorHoraExtra);
}

int BuscarPorCodigo(char Codigo[]) {
    for (int i = 0; i < TotalTrabajadores; i++) {
        if (strcmp(Trabajadores[i].CodigoTrabajador, Codigo) == 0) {
            return i;
        }
    }
    return -1;
}

void CargarArchivo() {
    FILE* F = fopen(Archivo, "r");
    if (!F) return;

    char Linea[200];
    fgets(Linea, sizeof(Linea), F);

    while (fgets(Linea, sizeof(Linea), F)) {
        Trabajador T;
        sscanf(Linea, "%15[^,],%49[^,],%49[^,],%f,%d",
               T.CodigoTrabajador,
               T.NombreTrabajador,
               T.CargoTrabajador,
               &T.SueldoBase,
               &T.HorasExtra);

        Trabajadores[TotalTrabajadores++] = T;
    }
    fclose(F);
}

void GuardarArchivo() {
    FILE* F = fopen(Archivo, "w");
    if (!F) {
        printf("Error al guardar el archivo\n");
        return;
    }

    fprintf(F, "CodigoTrabajador,NombreTrabajador,CargoTrabajador,SueldoBase,HorasExtra\n");

    for (int i = 0; i < TotalTrabajadores; i++) {
        fprintf(F, "%s,%s,%s,%.2f,%d\n",
                Trabajadores[i].CodigoTrabajador,
                Trabajadores[i].NombreTrabajador,
                Trabajadores[i].CargoTrabajador,
                Trabajadores[i].SueldoBase,
                Trabajadores[i].HorasExtra);
    }

    fclose(F);
    printf("Datos guardados correctamente\n");
}

void RegistrarTrabajador() {
    if (TotalTrabajadores >= MaxEmpleados) {
        printf("Limite de trabajadores alcanzado\n");
        return;
    }

    Trabajador T;

    printf("Codigo del trabajador: ");
    scanf("%15s", T.CodigoTrabajador);
    LimpiarBuffer();

    if (BuscarPorCodigo(T.CodigoTrabajador) != -1) {
        printf("El codigo ya existe\n");
        return;
    }

    printf("Nombre: ");
    fgets(T.NombreTrabajador, MaxNombre, stdin);
    T.NombreTrabajador[strcspn(T.NombreTrabajador, "\n")] = 0;

    printf("Cargo: ");
    fgets(T.CargoTrabajador, MaxCargo, stdin);
    T.CargoTrabajador[strcspn(T.CargoTrabajador, "\n")] = 0;

    do {
        printf("Sueldo base: ");
        scanf("%f", &T.SueldoBase);
    } while (T.SueldoBase <= 0);

    do {
        printf("Horas extra: ");
        scanf("%d", &T.HorasExtra);
    } while (T.HorasExtra < 0);

    Trabajadores[TotalTrabajadores++] = T;
    printf("Trabajador registrado correctamente\n");
}

void ListarTrabajadores() {
    printf("\nCodigo     Nombre               Cargo               Base     Extras    Total\n");

    for (int i = 0; i < TotalTrabajadores; i++) {
        printf("%-10s %-20s %-20s %.2f %8d %.2f\n",
               Trabajadores[i].CodigoTrabajador,
               Trabajadores[i].NombreTrabajador,
               Trabajadores[i].CargoTrabajador,
               Trabajadores[i].SueldoBase,
               Trabajadores[i].HorasExtra,
               CalcularSueldoTotal(Trabajadores[i]));
    }
}

void BuscarTrabajador() {
    char Texto[50];
    printf("Ingrese codigo o nombre: ");
    fgets(Texto, 50, stdin);
    Texto[strcspn(Texto, "\n")] = 0;

    for (int i = 0; i < TotalTrabajadores; i++) {
        if (strcmp(Trabajadores[i].CodigoTrabajador, Texto) == 0 ||
            strstr(Trabajadores[i].NombreTrabajador, Texto)) {

            printf("\nCodigo: %s\nNombre: %s\nCargo: %s\nSueldo total: %.2f\n",
                   Trabajadores[i].CodigoTrabajador,
                   Trabajadores[i].NombreTrabajador,
                   Trabajadores[i].CargoTrabajador,
                   CalcularSueldoTotal(Trabajadores[i]));
        }

        if (!strcmp(Trabajadores[i].CodigoTrabajador, Texto) == 0 ||
            strstr(Trabajadores[i].NombreTrabajador, Texto)) {

            printf("\n Trabajador no encontrado\n");
        }
    }
}

void ActualizarTrabajador() {
    char Codigo[MaxCodigo];
    printf("Codigo del trabajador a actualizar: ");
    scanf("%15s", Codigo);
    LimpiarBuffer();

    int Pos = BuscarPorCodigo(Codigo);
    if (Pos == -1) {
        printf("Trabajador no encontrado\n");
        return;
    }

    printf("Nuevo nombre: ");
    fgets(Trabajadores[Pos].NombreTrabajador, MaxNombre, stdin);
    Trabajadores[Pos].NombreTrabajador[strcspn(Trabajadores[Pos].NombreTrabajador, "\n")] = 0;

    printf("Nuevo cargo: ");
    fgets(Trabajadores[Pos].CargoTrabajador, MaxCargo, stdin);
    Trabajadores[Pos].CargoTrabajador[strcspn(Trabajadores[Pos].CargoTrabajador, "\n")] = 0;

    do {
        printf("Nuevo sueldo base: ");
        scanf("%f", &Trabajadores[Pos].SueldoBase);
    } while (Trabajadores[Pos].SueldoBase <= 0);

    do {
        printf("Nuevas horas extra: ");
        scanf("%d", &Trabajadores[Pos].HorasExtra);
    } while (Trabajadores[Pos].HorasExtra < 0);

    printf("Trabajador actualizado\n");
}

void EliminarTrabajador() {
    char Codigo[MaxCodigo];
    printf("Codigo del trabajador a eliminar: ");
    scanf("%15s", Codigo);
    LimpiarBuffer();

    int Pos = BuscarPorCodigo(Codigo);
    if (Pos == -1) {
        printf("Trabajador no encontrado\n");
        return;
    }

    char Opcion;
    printf("Confirmar eliminacion (s/n): ");
    scanf(" %c", &Opcion);

    if (Opcion == 's' || Opcion == 'S') {
        for (int i = Pos; i < TotalTrabajadores - 1; i++) {
            Trabajadores[i] = Trabajadores[i + 1];
        }
        TotalTrabajadores--;
        printf("Trabajador eliminado\n");
    }
}

int main() {
    int Opcion;
    CargarArchivo();

    do {
        printf("\n===== MENU TRABAJADORES =====\n");
        printf("1. Registrar trabajador\n");
        printf("2. Listar trabajadores\n");
        printf("3. Buscar trabajador\n");
        printf("4. Actualizar trabajador\n");
        printf("5. Eliminar trabajador\n");
        printf("6. Guardar cambios\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &Opcion);
        LimpiarBuffer();

        switch (Opcion) {
            case 1: RegistrarTrabajador(); break;
            case 2: ListarTrabajadores(); break;
            case 3: BuscarTrabajador(); break;
            case 4: ActualizarTrabajador(); break;
            case 5: EliminarTrabajador(); break;
            case 6: GuardarArchivo(); break;
            case 0:
                GuardarArchivo();
                printf("Saliendo del sistema\n");
                break;
            default:
                printf("Opcion invalida\n");
        }

    } while (Opcion != 0);

    return 0;
}