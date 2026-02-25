#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_TAREAS 100
#define ARCHIVO "tareas.dat"

typedef struct {
    char titulo[100];
    char descripcion[250];
    int estado;              
    int dificultad;          
    char vencimiento[11];
    char creacion[20];
    char ultimaEdicion[20];
} Tarea;

Tarea tareas[MAX_TAREAS];
int totalTareas = 0;

/* ================== PROTOTIPOS ================== copilador  */
void menuPrincipal();
void verMisTareas();
void listarTareas(int filtro);
void mostrarDetalles(Tarea *t);
void editarTarea(Tarea *t);
void agregarTarea();
void buscarTarea();
void guardarArchivo();
void cargarArchivo();
void obtenerFechaActual(char *buffer);
void limpiarBuffer();
const char* textoEstado(int e);
const char* textoDificultad(int d);
int contieneTexto(const char *texto, const char *clave);

/* ================== MAIN ================== */

int main(){

    cargarArchivo();   

    int opcion;

    do{
        menuPrincipal();
        printf("> ");

        if(scanf("%d",&opcion)!=1){
            printf("Entrada invalida.\n");
            limpiarBuffer();
            continue;
        }

        switch(opcion){
            case 1: verMisTareas(); break;
            case 2: buscarTarea(); break;
            case 3: agregarTarea(); break;
            case 0:
                guardarArchivo();
                printf("Datos guardados. Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }

    }while(opcion!=0);

    return 0;
}
/* ================== MENUS ================== */

void menuPrincipal(){
    printf("[1] Ver Mis Tareas\n");
    printf("[2] Buscar una Tarea\n");
    printf("[3] Agregar una Tarea\n");
    printf("[0] Salir\n\n");
}
void verMisTareas(){

    int opcion;

    do{
        printf("\n--- VER TAREAS ---\n");
        printf("[1] Todas\n");
        printf("[2] Pendientes\n");
        printf("[3] En curso\n");
        printf("[4] Terminadas\n");
        printf("[5] Canceladas\n");
        printf("[0] Volver\n> ");

        scanf("%d",&opcion);

        switch(opcion){
            case 1: listarTareas(-1); break;
            case 2: listarTareas(0); break;
            case 3: listarTareas(1); break;
            case 4: listarTareas(2); break;
            case 5: listarTareas(3); break;
        }

    }while(opcion!=0);
}


/* ================== LISTADO ================== */

void listarTareas(int filtro){

    if(totalTareas==0){
        printf("\nNo hay tareas cargadas.\n");
        return;
    }

    int indices[MAX_TAREAS];
    int cantidad=0;

    for(int i=0;i<totalTareas;i++){
        if(filtro==-1 || tareas[i].estado==filtro){
            indices[cantidad++]=i;
        }
    }

    if(cantidad==0){
        printf("\nNo hay tareas con ese estado.\n");
        return;
    }

    int opcion;

    do{
        printf("\n--- LISTADO ---\n");

        for(int i=0;i<cantidad;i++){
            printf("[%d] %s (%s)\n",
                   i+1,
                   tareas[indices[i]].titulo,
                   textoEstado(tareas[indices[i]].estado));
        }

        printf("[0] Volver\n> ");
        scanf("%d",&opcion);

        if(opcion>0 && opcion<=cantidad){
            /*
                & significa "dirección de".
                Pasamos la dirección para trabajar con punteros.
            */
            mostrarDetalles(&tareas[indices[opcion-1]]);
        }

    }while(opcion!=0);
}


/* ================== DETALLES ================== */

void mostrarDetalles(Tarea *t){

    /*
        Tarea *t es un puntero.
        -> se usa para acceder a campos de una estructura apuntada.
    */

    printf("\n===== DETALLES =====\n");
    printf("Titulo: %s\n", t->titulo);
    printf("Descripcion: %s\n", strlen(t->descripcion)>0 ? t->descripcion : "Sin descripcion");
    printf("Estado: %s\n", textoEstado(t->estado));
    printf("Dificultad: %s\n", textoDificultad(t->dificultad));
    printf("Vencimiento: %s\n", strlen(t->vencimiento)>0 ? t->vencimiento : "Sin datos");
    printf("Creacion: %s\n", t->creacion);
    printf("Ultima edicion: %s\n", t->ultimaEdicion);

    char op;
    printf("\nEditar (E) o volver (0)?\n> ");
    scanf(" %c",&op);

    if(op=='E'||op=='e'){
        editarTarea(t);
    }
}


/* ================== EDITAR ================== */

void editarTarea(Tarea *t){

    char buffer[256];
    limpiarBuffer();

    printf("\n--- EDITAR TAREA ---\n");

    printf("Nuevo titulo (Enter para mantener): ");
    fgets(buffer,256,stdin);
    buffer[strcspn(buffer,"\n")]=0;
    if(strlen(buffer)>0) strcpy(t->titulo,buffer);

    printf("Nueva descripcion: ");
    fgets(buffer,256,stdin);
    buffer[strcspn(buffer,"\n")]=0;
    if(strlen(buffer)>0) strcpy(t->descripcion,buffer);

    printf("Estado (0-3): ");
    fgets(buffer,256,stdin);
    if(strlen(buffer)>1){
        int e=atoi(buffer);
        if(e>=0 && e<=3) t->estado=e;
    }

    printf("Dificultad (1-3): ");
    fgets(buffer,256,stdin);
    if(strlen(buffer)>1){
        int d=atoi(buffer);
        if(d>=1 && d<=3) t->dificultad=d;
    }

    printf("Nuevo vencimiento: ");
    fgets(buffer,256,stdin);
    buffer[strcspn(buffer,"\n")]=0;
    if(strlen(buffer)>0) strcpy(t->vencimiento,buffer);

    obtenerFechaActual(t->ultimaEdicion);

    printf("Tarea actualizada correctamente.\n");
}


/* ================== AGREGAR ================== */

void agregarTarea(){

    if(totalTareas>=MAX_TAREAS){
        printf("Limite alcanzado.\n");
        return;
    }

    Tarea nueva;
    limpiarBuffer();

    printf("\n--- NUEVA TAREA ---\n");

    printf("Titulo: ");
    fgets(nueva.titulo,100,stdin);
    nueva.titulo[strcspn(nueva.titulo,"\n")]=0;

    printf("Descripcion: ");
    fgets(nueva.descripcion,250,stdin);
    nueva.descripcion[strcspn(nueva.descripcion,"\n")]=0;

    printf("Estado (0-3): ");
    scanf("%d",&nueva.estado);
    limpiarBuffer();
    if(nueva.estado<0 || nueva.estado>3) nueva.estado=0;

    printf("Dificultad (1-3): ");
    scanf("%d",&nueva.dificultad);
    limpiarBuffer();
    if(nueva.dificultad<1 || nueva.dificultad>3) nueva.dificultad=1;

    printf("Vencimiento (opcional): ");
    fgets(nueva.vencimiento,11,stdin);
    nueva.vencimiento[strcspn(nueva.vencimiento,"\n")]=0;

    obtenerFechaActual(nueva.creacion);
    strcpy(nueva.ultimaEdicion,nueva.creacion);

    tareas[totalTareas++] = nueva;

    printf("Tarea agregada correctamente.\n");
}


/* ================== BUSCAR ================== */

void buscarTarea(){

    char clave[100];
    limpiarBuffer();

    printf("Buscar titulo: ");
    fgets(clave,100,stdin);
    clave[strcspn(clave,"\n")]=0;

    for(int i=0;i<totalTareas;i++){
        if(contieneTexto(tareas[i].titulo,clave)){
            mostrarDetalles(&tareas[i]);
        }
    }
}


/* ================== ARCHIVOS ================== */

void guardarArchivo(){
    FILE *f=fopen(ARCHIVO,"wb");
    if(f!=NULL){
        fwrite(&totalTareas,sizeof(int),1,f);
        fwrite(tareas,sizeof(Tarea),totalTareas,f);
        fclose(f);
    }
}

void cargarArchivo(){
    FILE *f=fopen(ARCHIVO,"rb");
    if(f!=NULL){
        fread(&totalTareas,sizeof(int),1,f);
        fread(tareas,sizeof(Tarea),totalTareas,f);
        fclose(f);
    }
}


/* ================== UTILIDADES ================== */

void obtenerFechaActual(char *buffer){
    time_t t=time(NULL);
    struct tm *tm=localtime(&t);
    strftime(buffer,20,"%d/%m/%Y %H:%M",tm);
}

void limpiarBuffer(){
    while(getchar()!='\n');
}

const char* textoEstado(int e){
    if(e==0) return "Pendiente";
    if(e==1) return "En curso";
    if(e==2) return "Terminada";
    if(e==3) return "Cancelada";
    return "";
}

const char* textoDificultad(int d){
    if(d==1) return "★☆☆";
    if(d==2) return "★★☆";
    if(d==3) return "★★★";
    return "";
}

int contieneTexto(const char *texto,const char *clave){
    char t1[100],t2[100];
    strcpy(t1,texto);
    strcpy(t2,clave);
    for(int i=0;t1[i];i++) t1[i]=tolower(t1[i]);
    for(int i=0;t2[i];i++) t2[i]=tolower(t2[i]);
    return strstr(t1,t2)!=NULL;
}