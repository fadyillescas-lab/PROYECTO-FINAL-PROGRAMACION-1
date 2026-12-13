
//  DESAFIO DE ESTACIONAMIENTO  -  Proyecto Final Programacion I
//  Objetivo: mover los vehiculos para que el auto ROJO llegue a la
//  SALIDA (lado derecho de la fila 2) sin pasarse del limite de
//  movimientos.

#include "raylib.h"     
#include <iostream>     
#include <string>       
#include <vector>       
using namespace std; 

const int F = 6;               
const int C = 6;                
const int FILA_SALIDA = 2;      
const int VACIO = 0;            
const int MURO = 1;            

const int COSTO_AUTO = 1;      
const int COSTO_CAMION = 2;     

const int PUNTOS_BASE = 500;            
const int PUNTOS_POR_MOVIMIENTO = 20;   
const int PUNTOS_POR_LIBRE = 5;         
const int JUGANDO = 0;         
const int GANO = 1;
const int PERDIO = 2;
const int FIN = 3;

const int TAM = 95;            
const int X0 = 60;              
const int Y0 = 100;

const Color FONDO = {24, 28, 38, 255};
const Color PANEL = {36, 42, 56, 255};
const Color PISO = {60, 63, 70, 255};
const Color TEXTO = {235, 235, 240, 255};
const Color GRIS = {160, 168, 185, 255};
const Color VERDE = {46, 204, 113, 255};
const Color NARANJA = {243, 156, 18, 255};
const Color ROJO = {231, 76, 60, 255};
const Color AMARILLO = {241, 196, 15, 255};
const Color AZUL = {52, 152, 219, 255};
const Color MORADO = {155, 89, 182, 255};
const Color ROSADO = {231, 84, 128, 255};
const Color TURQUESA = {26, 188, 156, 255};

int contarLibres(const int m[][C], int i, int j) {
    if (i == F) {
        return 0;
    }
    if (j == C) {
        return contarLibres(m, i + 1, 0);
    }
    int libre = (m[i][j] == VACIO) ? 1 : 0;
    return libre + contarLibres(m, i, j + 1);
}

bool caminoLibre(const int m[][C], int fila, int j) {
    if (j == C) {
        return true;
    }
    if (m[fila][j] != VACIO) {
        return false;
    }
    return caminoLibre(m, fila, j + 1);
}

int sumaArreglo(const int v[], int n, int i) {
    if (i == n) {
        return 0;
    }
    return v[i] + sumaArreglo(v, n, i + 1);
}
// ---------------- Clase padre ----------------
class Vehiculo {

private:                    
    int fila;               
    int col;                
    int largo;             
    bool horizontal;       

public:
    Vehiculo(int f, int c, int l, bool h) : fila(f), col(c), largo(l), horizontal(h) {} 

    virtual ~Vehiculo() = default; 

    int getFila() const { 
        return fila; }
    int getCol() const { 
        return col; }
    int getLargo() const { 
        return largo; }
    bool esHorizontal() const { 
        return horizontal; }

    void desplazar(int df, int dc) {   
        fila = fila + df;
        col = col + dc;
    }

    virtual string getTipo() const = 0;
    virtual Color getColor() const = 0;

    virtual int getCosto() const {
        return COSTO_AUTO;
    }

    void dibujar(int numero, bool seleccionado) const {
        float x = X0 + col * TAM + 8;
        float y = Y0 + fila * TAM + 8;
        float ancho = TAM - 16;
        float alto = TAM - 16;
        if (horizontal) ancho = largo * TAM - 16;
        else alto = largo * TAM - 16;

        Rectangle r = {x, y, ancho, alto};
        DrawRectangleRounded(r, 0.35f, 8, getColor());          
        DrawText(to_string(numero).c_str(), (int)x + 10, (int)y + 8, 24, WHITE);
        if (seleccionado) {
            DrawRectangleLinesEx(r, 4, YELLOW);                 
        }
    }
};
// ---------------- Clases hijas ----------------
class AutoObjetivo : public Vehiculo {      

public:
    AutoObjetivo(int f, int c) : Vehiculo(f, c, 2, true) {}   

    string getTipo() const override { return "Auto rojo"; }    
    Color getColor() const override { return ROJO; }
};

class AutoNormal : public Vehiculo {  

private:
    Color color;                            

public:
    AutoNormal(int f, int c, bool h, Color co) : Vehiculo(f, c, 2, h), color(co) {}

    string getTipo() const override { return "Auto"; }       
    Color getColor() const override { return color; }
};

class Camion : public Vehiculo {            
public:
    Camion(int f, int c, bool h) : Vehiculo(f, c, 3, h) {}     

    string getTipo() const override { return "Camion"; }       
    Color getColor() const override { return {70, 80, 100, 255}; }
    int getCosto() const override { return COSTO_CAMION; }     
};

class Estacionamiento {
private:
    int tablero[F][C];              
    vector<Vehiculo*> vehiculos;   
     
    void marcar(Vehiculo* v, int valor) {
        for (int k = 0; k < v->getLargo(); k++) {
            if (v->esHorizontal()) tablero[v->getFila()][v->getCol() + k] = valor;
            else tablero[v->getFila() + k][v->getCol()] = valor;
        }
    }

public:
    Estacionamiento() {
        limpiar();
    }

    ~Estacionamiento() {
        limpiar();
    }

    void limpiar() {
        for (int k = 0; k < (int)vehiculos.size(); k++) {
            delete vehiculos[k];            
        }
        vehiculos.clear();

        for (int i = 0; i < F; i++) {       
            for (int j = 0; j < C; j++) {
                tablero[i][j] = VACIO;
            }
        }
    }

    void agregar(Vehiculo* v) {
        vehiculos.push_back(v);
        int numero = (int)vehiculos.size() + 1;     
        marcar(v, numero);
    }
    void ponerMuro(int f, int c) {
        tablero[f][c] = MURO;
    }
    int getCelda(int f, int c) const {
        if (f < 0 || f >= F || c < 0 || c >= C) {
            return MURO;                    
        }
        return tablero[f][c];
    }
    int cantidad() const {
        return (int)vehiculos.size();
    }
    Vehiculo* getVehiculo(int k) const {
        return vehiculos[k];
    }

    bool puedeMover(int k, int df, int dc) const {
        Vehiculo* v = vehiculos[k];

        if (v->esHorizontal() && df != 0) return false;
        if (!v->esHorizontal() && dc != 0) return false;

        int f = v->getFila() + df;
        int c = v->getCol() + dc;
        if (df == 1) f = v->getFila() + v->getLargo();     
        if (dc == 1) c = v->getCol() + v->getLargo();      

        return getCelda(f, c) == VACIO;
    }

    bool mover(int k, int df, int dc) {
        if (!puedeMover(k, df, dc)) {
            return false;
        }
        Vehiculo* v = vehiculos[k];
        marcar(v, VACIO);           
        v->desplazar(df, dc);       
        marcar(v, k + 2);           
        return true;
    }

    bool rojoEnSalida() const {
        Vehiculo* rojo = vehiculos[0];
        return rojo->getCol() + rojo->getLargo() == C;
    }
    int espaciosLibres() const {
        return contarLibres(tablero, 0, 0);
    }
    bool caminoDespejado() const {
        Vehiculo* rojo = vehiculos[0];
        return caminoLibre(tablero, FILA_SALIDA, rojo->getCol() + rojo->getLargo());
    }
};

class Juego {
private:
    Estacionamiento parqueo;
    string nombres[3] = {"Facil", "Intermedio", "Dificil"};   
    int limites[3] = {20, 30, 60};                            
    int puntajes[3] = {0, 0, 0};                              
    int nivel = 0;
    int movimientos = 0;
    int seleccionado = 0;
    int estado = JUGANDO;
    bool verMatriz = false;
    string mensaje = "";

    void cargarNivel(int n) {
        parqueo.limpiar();
        nivel = n;
        movimientos = 0;
        seleccionado = 0;
        estado = JUGANDO;
        mensaje = "Nivel " + to_string(n + 1) + ": lleva el auto ROJO a la SALIDA";

        if (n == 0) {                                           
            parqueo.agregar(new AutoObjetivo(2, 0));
            parqueo.agregar(new AutoNormal(1, 2, false, MORADO));
            parqueo.agregar(new AutoNormal(2, 4, false, AMARILLO));
            parqueo.agregar(new Camion(4, 3, true));
        } else if (n == 1) {                                   
            parqueo.agregar(new AutoObjetivo(2, 0));
            parqueo.agregar(new AutoNormal(0, 0, false, VERDE));
            parqueo.agregar(new Camion(0, 2, true));
            parqueo.agregar(new AutoNormal(1, 3, false, AZUL));
            parqueo.agregar(new Camion(1, 5, false));
            parqueo.agregar(new AutoNormal(3, 0, true, AMARILLO));
            parqueo.agregar(new AutoNormal(3, 2, false, ROSADO));
            parqueo.agregar(new AutoNormal(4, 4, true, TURQUESA));
            parqueo.agregar(new Camion(5, 2, true));
            parqueo.ponerMuro(5, 0);
        } else {                                                
            parqueo.agregar(new AutoObjetivo(2, 0));
            parqueo.agregar(new AutoNormal(0, 3, true, VERDE));
            parqueo.agregar(new AutoNormal(0, 5, false, AZUL));
            parqueo.agregar(new AutoNormal(1, 0, true, AMARILLO));
            parqueo.agregar(new AutoNormal(1, 2, false, MORADO));
            parqueo.agregar(new AutoNormal(1, 4, false, ROSADO));
            parqueo.agregar(new AutoNormal(2, 3, false, TURQUESA));
            parqueo.agregar(new AutoNormal(3, 1, true, NARANJA));
            parqueo.agregar(new AutoNormal(3, 4, true, VERDE));
            parqueo.agregar(new AutoNormal(4, 0, false, AZUL));
            parqueo.agregar(new AutoNormal(4, 2, true, AMARILLO));
            parqueo.agregar(new AutoNormal(4, 5, false, MORADO));
            parqueo.agregar(new Camion(5, 2, true));
            parqueo.ponerMuro(0, 1);
            parqueo.ponerMuro(5, 1);
        }
    }
    void moverSeleccionado(int df, int dc) {
        if (parqueo.mover(seleccionado, df, dc)) {
            movimientos = movimientos + parqueo.getVehiculo(seleccionado)->getCosto();
            mensaje = "";
            revisarEstado();
        } else {
            mensaje = "No se puede mover ahi (choque, borde o direccion)";
        }
    }
    void revisarEstado() {
        if (parqueo.rojoEnSalida()) {
            estado = GANO;
            int sobran = limites[nivel] - movimientos;
            puntajes[nivel] = PUNTOS_BASE + sobran * PUNTOS_POR_MOVIMIENTO
                            + parqueo.espaciosLibres() * PUNTOS_POR_LIBRE;
        } else if (movimientos >= limites[nivel]) {
            estado = PERDIO;
        }
    }

    void leerTeclas() {
        if (IsKeyPressed(KEY_R)) cargarNivel(nivel);           
        if (IsKeyPressed(KEY_M)) verMatriz = !verMatriz;       

        if (estado == GANO && IsKeyPressed(KEY_N)) {           
            if (nivel < 2) cargarNivel(nivel + 1);
            else estado = FIN;
            return;
        }
        if (estado == FIN && IsKeyPressed(KEY_N)) {            
            puntajes[0] = puntajes[1] = puntajes[2] = 0;
            cargarNivel(0);
            return;
        }
        if (estado != JUGANDO) {
            return;
        }

        for (int k = 0; k < 9; k++) {
            if (IsKeyPressed(KEY_ONE + k) && k < parqueo.cantidad()) {
                seleccionado = k;
            }
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();
            if (mouse.x >= X0 && mouse.y >= Y0) {
                int f = ((int)mouse.y - Y0) / TAM;
                int c = ((int)mouse.x - X0) / TAM;
                int valor = parqueo.getCelda(f, c);
                if (valor >= 2) seleccionado = valor - 2;
            }
        }
        if (IsKeyPressed(KEY_UP)) moverSeleccionado(-1, 0);
        if (IsKeyPressed(KEY_DOWN)) moverSeleccionado(1, 0);
        if (IsKeyPressed(KEY_LEFT)) moverSeleccionado(0, -1);
        if (IsKeyPressed(KEY_RIGHT)) moverSeleccionado(0, 1);
    }
    void dibujarTablero() {
        DrawRectangle(X0 - 12, Y0 - 12, C * TAM + 24, F * TAM + 24, GRIS);  
        for (int i = 0; i < F; i++) {
            for (int j = 0; j < C; j++) {
                int x = X0 + j * TAM;
                int y = Y0 + i * TAM;
                if (parqueo.getCelda(i, j) == MURO) {
                    DrawRectangle(x, y, TAM, TAM, BLACK);
                    DrawText("MURO", x + 20, y + 38, 20, NARANJA);
                } else {
                    DrawRectangle(x, y, TAM, TAM, PISO);
                    DrawRectangleLines(x, y, TAM, TAM, FONDO);
                }
            }
        }
        Color colorSalida = NARANJA;
        if (parqueo.caminoDespejado()) colorSalida = VERDE;
        DrawRectangle(X0 + C * TAM, Y0 + FILA_SALIDA * TAM + 6, 58, TAM - 12, colorSalida);
        DrawText("SALIDA", X0 + C * TAM + 6, Y0 + FILA_SALIDA * TAM + 38, 14, FONDO);
    }
    void dibujarVehiculos() {
        for (int k = 0; k < parqueo.cantidad(); k++) {
            bool elegido = (k == seleccionado && estado == JUGANDO);
            parqueo.getVehiculo(k)->dibujar(k + 1, elegido);
        }
    }

    void dibujarMatriz() {
        for (int i = 0; i < F; i++) {
            for (int j = 0; j < C; j++) {
                int x = X0 + j * TAM + TAM - 30;
                int y = Y0 + i * TAM + TAM - 28;
                DrawRectangle(x - 4, y - 2, 30, 24, BLACK);
                DrawText(to_string(parqueo.getCelda(i, j)).c_str(), x, y, 20, AMARILLO);
            }
        }
    }

    void dibujarPanel() {
        int x = 725;
        DrawRectangle(705, 86, 310, 598, PANEL);

        DrawText(("NIVEL " + to_string(nivel + 1) + " / 3").c_str(), x, 110, 28, TEXTO);
        DrawText(nombres[nivel].c_str(), x, 146, 22, VERDE);
        DrawText(("Movimientos: " + to_string(movimientos) + " / " + to_string(limites[nivel])).c_str(),
                 x, 190, 20, TEXTO);
        DrawText(("Puntaje total: " + to_string(sumaArreglo(puntajes, 3, 0))).c_str(), x, 220, 20, AMARILLO);

        Vehiculo* v = parqueo.getVehiculo(seleccionado);
        DrawText("SELECCIONADO", x, 270, 16, GRIS);
        DrawText(("#" + to_string(seleccionado + 1) + " " + v->getTipo()).c_str(), x, 292, 22, v->getColor());
        DrawText(("Gasta " + to_string(v->getCosto()) + " movimiento(s)").c_str(), x, 320, 18, TEXTO);

        DrawText("RECURSIVIDAD", x, 370, 16, GRIS);
        if (parqueo.caminoDespejado()) DrawText("Camino a salida: LIBRE", x, 392, 18, VERDE);
        else DrawText("Camino a salida: BLOQUEADO", x, 392, 18, NARANJA);
        DrawText(("Espacios libres: " + to_string(parqueo.espaciosLibres())).c_str(), x, 418, 18, TEXTO);

        DrawText("CONTROLES", x, 470, 16, GRIS);
        DrawText("1-9 o clic: elegir", x, 494, 18, TEXTO);
        DrawText("Flechas: mover", x, 520, 18, TEXTO);
        DrawText("R: reiniciar nivel", x, 546, 18, TEXTO);
        DrawText("N: siguiente nivel", x, 572, 18, TEXTO);
        DrawText("M: ver matriz", x, 598, 18, TEXTO);
        DrawText("ESC: salir", x, 624, 18, TEXTO);
    }

    void dibujarFinal() {
        if (estado == JUGANDO) {
            return;
        }
        DrawRectangle(0, 0, 1040, 720, Fade(BLACK, 0.7f));
        DrawRectangle(200, 220, 640, 280, PANEL);

        if (estado == GANO) {
            DrawText("NIVEL COMPLETADO!", 290, 260, 44, VERDE);
            DrawText(("Puntaje del nivel: " + to_string(puntajes[nivel])).c_str(), 290, 340, 28, AMARILLO);
            DrawText("Presiona N para continuar", 290, 430, 22, GRIS);
        } else if (estado == PERDIO) {
            DrawText("SIN MOVIMIENTOS", 290, 260, 44, ROJO);
            DrawText(("Limite: " + to_string(limites[nivel]) + " movimientos").c_str(), 290, 340, 24, TEXTO);
            DrawText("Presiona R para reintentar", 290, 430, 22, GRIS);
        } else {
            DrawText("JUEGO COMPLETADO!", 290, 260, 44, AMARILLO);
            DrawText(("Puntaje final: " + to_string(sumaArreglo(puntajes, 3, 0))).c_str(), 290, 340, 28, TEXTO);
            DrawText("Presiona N para jugar de nuevo", 290, 430, 22, GRIS);
        }
    }

    void dibujar() {
        DrawText("DESAFIO DE ESTACIONAMIENTO", X0, 22, 36, TEXTO);
        DrawText("Lleva el auto ROJO (1) hasta la SALIDA", X0, 62, 18, GRIS);
        dibujarTablero();
        dibujarVehiculos();
        if (verMatriz) dibujarMatriz();
        dibujarPanel();
        DrawText(mensaje.c_str(), X0, 690, 20, AMARILLO);
        dibujarFinal();
    }

public:
    void ejecutar() {
        InitWindow(1040, 720, "Desafio de Estacionamiento - Programacion I");
        SetTargetFPS(60);
        cargarNivel(0);

        while (!WindowShouldClose()) {      
            leerTeclas();                   
            BeginDrawing();                 
            ClearBackground(FONDO);
            dibujar();
            EndDrawing();
        }
        CloseWindow();
    }
};

int main() {
    Juego juego;            
    juego.ejecutar();       
    return 0;
}
