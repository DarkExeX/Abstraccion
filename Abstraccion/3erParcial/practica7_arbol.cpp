#include "raylib.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include <stdexcept>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

const bool DIRIGIDO = true; // un arbol binario siempre es dirigido, cada arco va de PADRE a HIJO
const char* ARCHIVO_DEFECTO = "arbol.json";
const char* TITULO = "Practica 7: Arbol binario - Dijkstra interactivo (raylib)";


const int   MAX_N  = 20;
const int   INF    = 1000000;
const int   ANCHO  = 800, ALTO = 620;
const float R      = 24.0f;
const float DESP   = 12.0f; //separacion entre arcos de ida y vuelta, en el arbol nunca se usa pero lo dejo pq no quiero mas errores por si acaso

int N = 0;
string nombres[MAX_N];
int peso[MAX_N][MAX_N]; //costo de cada arista, si esta en -1 no hay arista
Vector2 posicion[MAX_N];

struct Arista { int a, b; };
vector<Arista> aristas; // no dirigido: una por par. Dirigido: una por arco

int raiz = -1; // nodo que no tiene padre
int niveles = 0; //cantidad de niveles (la raiz es el nivel 1)

string nombre(int i) { return nombres[i]; }

struct Estado {
    int dist[MAX_N];
    int prev[MAX_N];
    bool fijo[MAX_N];
    bool relajada[MAX_N][MAX_N];
    int actual;
    bool preparado, terminado, encontrado;
    vector<int> ruta;
};

Estado E;
int inicio = -1, fin = -1; //-1 significa sin elegir

void limpiar() {
    for (int i = 0; i < N; i++) {
        E.dist[i] = INF;
        E.prev[i] = -1;
        E.fijo[i] = false;
        for (int j = 0; j < N; j++) E.relajada[i][j] = false;
    }
    E.actual = -1;
    E.preparado = E.terminado = E.encontrado = false;
    E.ruta.clear();
}

//se llama cuando ya escogimos el nodo inicial y final
void preparar() {
    limpiar();
    if (inicio >= 0 && fin >= 0) {
        E.dist[inicio] = 0;
        E.preparado = true;
    }
}


void paso() {
    if (!E.preparado || E.terminado) return;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) E.relajada[i][j] = false;

    int u = -1;
    for (int i = 0; i < N; i++)
        if (!E.fijo[i] && E.dist[i] < INF && (u == -1 || E.dist[i] < E.dist[u])) u = i;

    if (u == -1) { E.terminado = true; E.actual = -1; return; }   // no hay ruta

    E.fijo[u] = true;
    E.actual = u;

    //llegamos al nodo final, se reconstruye la ruta siguiendo prev
    if (u == fin) {
        E.terminado = E.encontrado = true;
        for (int x = fin; x != -1; x = E.prev[x]) E.ruta.insert(E.ruta.begin(), x);
        return;
    }

    for (int v = 0; v < N; v++) {
        if (peso[u][v] >= 0 && !E.fijo[v]) {
            E.relajada[u][v] = true;
            if (!DIRIGIDO) E.relajada[v][u] = true;
            int nuevo = E.dist[u] + peso[u][v];
            if (nuevo < E.dist[v]) {
                E.dist[v] = nuevo;
                E.prev[v] = u;
            }
        }
    }
}

//termina de resolver de una vez
void resolver() {
    while (E.preparado && !E.terminado) paso();
}

Vector2 vec(float x, float y) { Vector2 v; v.x = x; v.y = y; return v; }
Vector2 vSuma(Vector2 a, Vector2 b) { return vec(a.x + b.x, a.y + b.y); }
Vector2 vResta(Vector2 a, Vector2 b) { return vec(a.x - b.x, a.y - b.y); }
Vector2 vEscala(Vector2 a, float k) { return vec(a.x * k, a.y * k); }
float vLongitud(Vector2 a) { return sqrtf(a.x * a.x + a.y * a.y); }
Vector2 vNormal(Vector2 a) { float l = vLongitud(a); return (l > 0.0001f) ? vec(a.x / l, a.y / l) : vec(1.0f, 0.0f); }
Vector2 vPerp(Vector2 a) { return vec(-a.y, a.x); }   // perpendicular (a la derecha al mirar en la direccion a)

vector<vector<int> > leerMatriz(const json& m, int n, const string& clave) {
    if (!m.is_array() || (int)m.size() != n)
        throw runtime_error("'" + clave + "' debe ser una matriz de " + to_string(n) + "x" + to_string(n) + ".");

    vector<vector<int> > r(n, vector<int>(n, -1));
    for (int i = 0; i < n; ++i) {
        if (!m[i].is_array() || (int)m[i].size() != n)
            throw runtime_error("La fila " + to_string(i) + " de '" + clave + "' no tiene " + to_string(n) + " columnas.");
        for (int k = 0; k < n; ++k) {
            if (m[i][k].is_null()) continue;
            if (!m[i][k].is_number_integer())
                throw runtime_error("'" + clave + "' [" + to_string(i) + "][" + to_string(k) + "] no es un entero ni null.");
            int valor = m[i][k].get<int>();
            if (valor < 0)
                throw runtime_error("'" + clave + "' [" + to_string(i) + "][" + to_string(k) + "]: Dijkstra no admite pesos negativos.");
            r[i][k] = valor;
        }
    }
    return r;
}


void validarArbolBinario() {
    int padres[MAX_N], hijos[MAX_N];
    for (int i = 0; i < N; i++) padres[i] = hijos[i] = 0;
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++)
            if (peso[a][b] >= 0) { hijos[a]++; padres[b]++; }

    raiz = -1;
    niveles = 0;
    for (int i = 0; i < N; i++) {
        if (hijos[i] > 2)
            throw runtime_error("El nodo " + nombres[i] + " tiene " + to_string(hijos[i]) + " hijos (un arbol binario admite maximo 2).");
        if (padres[i] > 1)
            throw runtime_error("El nodo " + nombres[i] + " tiene " + to_string(padres[i]) + " padres (en un arbol cada nodo tiene 1).");
        if (padres[i] == 0) {
            if (raiz != -1)
                throw runtime_error("Hay mas de una raiz: " + nombres[raiz] + " y " + nombres[i] + " no tienen padre.");
            raiz = i;
        }
    }
    if (raiz == -1)
        throw runtime_error("No hay raiz: todos los nodos tienen padre (hay un ciclo).");

    // recorrido por niveles desde la raiz: confirma que se llega a todos y cuenta los niveles
    int nivel[MAX_N];
    for (int i = 0; i < N; i++) nivel[i] = -1;
    vector<int> cola;
    cola.push_back(raiz);
    nivel[raiz] = 1;
    for (size_t k = 0; k < cola.size(); k++) {
        int u = cola[k];
        if (nivel[u] > niveles) niveles = nivel[u];
        for (int v = 0; v < N; v++)
            if (peso[u][v] >= 0 && nivel[v] == -1) { nivel[v] = nivel[u] + 1; cola.push_back(v); }
    }
    for (int i = 0; i < N; i++)
        if (nivel[i] == -1)
            throw runtime_error("El nodo " + nombres[i] + " no se alcanza desde la raiz " + nombres[raiz] + " (hay un ciclo o un pedazo suelto).");
}


bool cargarJSON(const string& archivo, string& error) {
    ifstream f(archivo.c_str());
    if (!f.is_open()) {
        error = "No se pudo abrir '" + archivo + "'. Revisa que este en la misma carpeta.";
        return false;
    }

    try {
        json j = json::parse(f);
        const json& jc = j;

        const json& vs = jc.at("vertices");
        if (!vs.is_array() || vs.empty())
            throw runtime_error("'vertices' debe ser una lista con al menos un vertice.");
        int n = (int)vs.size();
        if (n > MAX_N)
            throw runtime_error("El grafo tiene " + to_string(n) + " nodos y el limite es " + to_string(MAX_N) + ".");

        vector<bool> asignado(n, false);
        for (int k = 0; k < n; ++k) {
            int id = vs[k].at("id").get<int>();
            if (id < 0 || id >= n || asignado[id])
                throw runtime_error("Los 'id' de los vertices deben ir de 0 a n-1 sin repetirse.");
            nombres[id] = vs[k].at("nombre").get<string>();
            asignado[id] = true;

            if (!vs[k].contains("x") || !vs[k].contains("y"))
                throw runtime_error("El vertice " + nombres[id] + " no trae su posicion: faltan 'x' e 'y'.");
            float px = vs[k].at("x").get<float>(), py = vs[k].at("y").get<float>();
            if (px < R || px > ANCHO - R || py < R || py > ALTO - R)
                throw runtime_error("El vertice " + nombres[id] + " queda fuera de la ventana (x entre " + to_string((int)R) + " y " +
                                    to_string((int)(ANCHO - R)) + ", y entre " + to_string((int)R) + " y " + to_string((int)(ALTO - R)) + ").");
            posicion[id] = vec(px, py);

            for (int q = 0; q < id; ++q)
                if (asignado[q] && nombres[q] == nombres[id])
                    throw runtime_error("Nombre de vertice repetido: " + nombres[id]);
        }

        json::const_iterator itC = jc.find("matriz_adyacencia_costo");
        json::const_iterator itU = jc.find("matriz_adyacencia");

        vector<vector<int> > mC;
        if (itC != jc.end())
            mC = leerMatriz(*itC, n, "matriz_adyacencia_costo");
        else if (itU != jc.end())
            mC = leerMatriz(*itU, n, "matriz_adyacencia");
        else
            throw runtime_error("No se encontro 'matriz_adyacencia_costo' ni 'matriz_adyacencia'.");

        //pesos y aristas
        N = n;
        for (int a = 0; a < MAX_N; a++)
            for (int b = 0; b < MAX_N; b++) peso[a][b] = -1;
        aristas.clear();

        for (int a = 0; a < n; ++a) {
            for (int b = 0; b < n; ++b) {
                if (a == b) continue;

                int de = a, hacia = b;
                if (!DIRIGIDO) {
                    if (b < a) continue;
                    if (mC[a][b] == -1) { de = b; hacia = a; }
                }

                int c = mC[de][hacia];
                if (c == -1) continue; // no hay arista

                peso[a][b] = c;
                if (!DIRIGIDO) peso[b][a] = c;

                Arista ar; ar.a = a; ar.b = b;
                aristas.push_back(ar);
            }
        }

        if (jc.at("grafo").value("dirigido", false) != DIRIGIDO)
            cout << "Aviso: el campo \"dirigido\" del archivo no coincide con el tipo de esta practica ("
                 << (DIRIGIDO ? "dirigido" : "no dirigido") << "). Se usa el de la practica." << endl;

        validarArbolBinario();

    } catch (const std::exception& ex) {
        error = "El archivo '" + archivo + "' no es valido: " + ex.what();
        return false;
    }
    return true;
}

bool boton(Rectangle r, const char* texto, Vector2 mouse) {
    bool encima = CheckCollisionPointRec(mouse, r);
    DrawRectangleRec(r, encima ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(r, 2, DARKGRAY);
    int w = MeasureText(texto, 18);
    DrawText(texto, (int)(r.x + (r.width - w) / 2), (int)(r.y + 10), 18, DARKGRAY);
    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void anillo(Vector2 p, float r, Color c) {
    for (int k = 0; k < 3; k++) DrawCircleLines((int)p.x, (int)p.y, r + k, c);
}

bool enRuta(const Estado& e, int i) {
    for (size_t k = 0; k < e.ruta.size(); k++) if (e.ruta[k] == i) return true;
    return false;
}

bool aristaEnRuta(const Estado& e, int a, int b) {
    for (size_t k = 1; k < e.ruta.size(); k++) {
        int x = e.ruta[k - 1], y = e.ruta[k];
        if (x == a && y == b) return true;
        if (!DIRIGIDO && x == b && y == a) return true;
    }
    return false;
}

void dibujarFlecha(Vector2 punta, Vector2 dir, float tam, Color c) {
    Vector2 base = vResta(punta, vEscala(dir, tam));
    Vector2 p = vPerp(dir);
    Vector2 a = vSuma(base, vEscala(p, tam * 0.5f));
    Vector2 b = vResta(base, vEscala(p, tam * 0.5f));
    DrawTriangle(punta, a, b, c);   // raylib solo pinta triangulos en sentido antihorario,
    DrawTriangle(punta, b, a, c);   // por eso se dibujan los dos ordenes
}

//desplazamiento lateral de la arista "a" a "b" (solo si en un digrafo existe tambien de "b" a "a")
float desplazamiento(int a, int b) {
    return (DIRIGIDO && peso[b][a] >= 0) ? DESP : 0.0f;
}

//linea de la arista a -> b (con flecha si el grafo es dirigido)
void trazo(int a, int b, float grosor, Color c, bool flecha) {
    Vector2 dir = vNormal(vResta(posicion[b], posicion[a]));
    Vector2 off = vEscala(vPerp(dir), desplazamiento(a, b));
    Vector2 p1 = vSuma(posicion[a], off);
    Vector2 p2 = vSuma(posicion[b], off);
    DrawLineEx(p1, p2, grosor, c);
    if (DIRIGIDO && flecha)
        dibujarFlecha(vResta(p2, vEscala(dir, R + 3.0f)), dir, 10.0f + grosor * 1.5f, c);
}


Vector2 puntoPeso(int a, int b) {
    float desp = desplazamiento(a, b);
    Vector2 dir = vNormal(vResta(posicion[b], posicion[a]));
    float t = (desp != 0.0f) ? 0.35f : 0.5f;
    Vector2 p = vSuma(posicion[a], vEscala(vResta(posicion[b], posicion[a]), t));
    return vSuma(p, vEscala(vPerp(dir), desp));
}


void mostrarVentanaError(const string& mensaje) {
    InitWindow(1200, 220, "Error al cargar el JSON"); // NUEVO: 1200 de ancho (antes 900) para que quepa el mensaje en una linea
    SetTargetFPS(30);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("No se pudo cargar el arbol", 24, 24, 24, YELLOW);
        // NUEVO: el mensaje va en una sola linea (antes se partia en varias con textoAjustado)
        DrawText(mensaje.c_str(), 24, 70, 18, RAYWHITE);
        DrawText("Cierra esta ventana (ESC) y revisa el archivo .json", 24, 175, 16, LIGHTGRAY);
        EndDrawing();
    }
    CloseWindow();
}

int main(int argc, char* argv[]) {
    string archivoJSON = (argc > 1) ? argv[1] : ARCHIVO_DEFECTO;
    string error;
    if (!cargarJSON(archivoJSON, error)) {
        cout << "Error: " << error << endl;
        mostrarVentanaError(error);
        return 1;
    }

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(ANCHO, ALTO, TITULO);
    SetTargetFPS(60);

    inicio = fin = -1;
    limpiar();

    const Rectangle bPaso     = { 430,  12, 100, 38 };
    const Rectangle bResolver = { 540,  12, 110, 38 };
    const Rectangle bReinicio = { 660,  12, 110, 38 };

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        bool sobreBoton = CheckCollisionPointRec(mouse, bPaso) || CheckCollisionPointRec(mouse, bResolver) ||
                          CheckCollisionPointRec(mouse, bReinicio);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !sobreBoton) {
            for (int i = 0; i < N; i++) {
                if (CheckCollisionPointCircle(mouse, posicion[i], R + 4)) {
                    if (inicio < 0 || fin >= 0) {
                        inicio = i;
                        fin = -1;
                        limpiar();
                    } else if (i != inicio) {
                        fin = i;
                        preparar();
                    }
                    break;
                }
            }
        }

        if (IsKeyPressed(KEY_SPACE)) paso();
        if (IsKeyPressed(KEY_ENTER)) resolver();
        if (IsKeyPressed(KEY_R)) preparar();

        const Estado& e = E;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (size_t k = 0; k < aristas.size(); k++) {
            int a = aristas[k].a, b = aristas[k].b;
            if (e.relajada[a][b]) trazo(a, b, 16, Fade(YELLOW, 0.5f), false);
            trazo(a, b, 2, DARKGRAY, true);
        }

        // mejores rutas conocidas hasta ahora (se usa prev)
        for (int v = 0; v < N; v++)
            if (e.prev[v] >= 0) trazo(e.prev[v], v, 5, SKYBLUE, true);

        for (size_t k = 1; k < e.ruta.size(); k++) {
            trazo(e.ruta[k - 1], e.ruta[k], 14, Fade(GOLD, 0.4f), false);
            trazo(e.ruta[k - 1], e.ruta[k], 6, RED, true);
        }

        // pesos o costos de las aristas
        for (size_t k = 0; k < aristas.size(); k++) {
            int a = aristas[k].a, b = aristas[k].b;
            const char* t = TextFormat("%d", peso[a][b]);
            int w = MeasureText(t, 16);
            Vector2 mid = puntoPeso(a, b);
            DrawRectangle((int)mid.x - w / 2 - 4, (int)mid.y - 9, w + 8, 18, RAYWHITE);
            DrawText(t, (int)mid.x - w / 2, (int)mid.y - 8, 16, aristaEnRuta(e, a, b) ? RED : DARKGRAY);
        }

        // nodos
        for (int i = 0; i < N; i++) {
            Color fondo = LIGHTGRAY;
            if (e.dist[i] < INF) fondo = SKYBLUE; // frontera: ya tiene costo tentativo
            if (e.fijo[i]) fondo = GREEN; // distancia definitiva
            if (e.encontrado && enRuta(e, i)) fondo = GOLD; // forma parte de la ruta final
            if (e.encontrado && i == fin) fondo = LIME;
            if (!e.encontrado && i == e.actual) { // nodo recien fijado
                DrawCircleV(posicion[i], R + 7, Fade(GOLD, 0.45f));
                fondo = ORANGE;
            }

            DrawCircleV(posicion[i], R, fondo);
            DrawCircleLines((int)posicion[i].x, (int)posicion[i].y, R, DARKGRAY);

            if (i == inicio) anillo(posicion[i], R + 3, DARKGREEN);
            if (i == fin) anillo(posicion[i], R + 3, RED);

            if (i == raiz) {
                int wr = MeasureText("raiz", 14);
                DrawText("raiz", (int)posicion[i].x - wr / 2, (int)(posicion[i].y - R - 22), 14, DARKBLUE);
            }

            string letra = nombre(i);
            int wl = MeasureText(letra.c_str(), 16);
            if (e.preparado) {
                // letra arriba, costo acumulado abajo
                DrawText(letra.c_str(), (int)posicion[i].x - wl / 2, (int)posicion[i].y - 17, 16, DARKGRAY);
                const char* d = (e.dist[i] >= INF) ? "inf" : TextFormat("%d", e.dist[i]);
                int wd = MeasureText(d, 14);
                DrawText(d, (int)posicion[i].x - wd / 2, (int)posicion[i].y + 3, 14, MAROON);
            } else {
                DrawText(letra.c_str(), (int)posicion[i].x - wl / 2, (int)posicion[i].y - 8, 16, DARKGRAY);
            }
        }

        // encabezado
        DrawText("Practica 7 - Arbol binario", 20, 12, 24, BLUE);
        DrawText("(pesos = costos, arcos de padre a hijo)", 20, 42, 14, GRAY);
        DrawText(TextFormat("%s  -  arbol binario, %d nodos, %d arcos, raiz %s, %d niveles", archivoJSON.c_str(),
                            N, (int)aristas.size(), nombre(raiz).c_str(), niveles), 20, 62, 14, GRAY);

        // botones
        if (boton(bPaso, "Paso", mouse)) paso();
        if (boton(bResolver, "Resolver", mouse)) resolver();
        if (boton(bReinicio, "Reiniciar", mouse)) preparar();

        string estado;
        if (inicio < 0) {
            estado = "Selecciona el nodo de inicio";
        } else if (fin < 0) {
            estado = "Inicio: " + nombre(inicio) + "   |   Selecciona el nodo final";
        } else if (!e.terminado) {
            estado = "Inicio: " + nombre(inicio) + "   |   Fin: " + nombre(fin) + "   |   Pulsa Paso";
            if (e.actual >= 0) estado += "   |   Fijado: " + nombre(e.actual) + " (costo " + to_string(e.dist[e.actual]) + ")";
        } else if (e.encontrado) {
            estado = "Ruta mas economica: ";
            for (size_t k = 0; k < e.ruta.size(); k++) estado += nombre(e.ruta[k]) + (k + 1 < e.ruta.size() ? " -> " : "");
            estado += "   |   Costo total: " + to_string(e.dist[fin]);
        } else {
            estado = "No hay ruta de " + nombre(inicio) + " a " + nombre(fin) + " (solo se puede bajar de padre a hijo)";
        }
        DrawText(estado.c_str(), 20, ALTO - 62, 20, DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
