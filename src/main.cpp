#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using Id = long long;

class GrafoNoDirigido {
public:
    explicit GrafoNoDirigido(const std::string& nombre_archivo, int max_nodos = -1) {
        std::ifstream archivo(nombre_archivo);
        if (!archivo) {
            throw std::runtime_error("No se puede abrir el fichero: " + nombre_archivo);
        }

        std::string linea;
        Id u_raw, v_raw;
        while (archivo >> std::ws) {
            if (archivo.peek() == '#') {
                std::getline(archivo, linea);
                continue;
            }
            if (!(archivo >> u_raw >> v_raw)) {
                break;
            }

            int u = obtener_o_crear_indice(u_raw, max_nodos);
            int v = obtener_o_crear_indice(v_raw, max_nodos);
            if (u == -1 || v == -1 || u == v) {
                continue;
            }

            ady_[u].push_back(v);
            ady_[v].push_back(u);
        }

        // Limpiar duplicados paralelos para tener un grafo simple no dirigido
        for (auto& vecinos : ady_) {
            std::sort(vecinos.begin(), vecinos.end());
            vecinos.erase(std::unique(vecinos.begin(), vecinos.end()), vecinos.end());
        }
    }

    int num_vertices() const {
        return static_cast<int>(ady_.size());
    }

    long long num_aristas() const {
        long long suma = 0;
        for (const auto& vecinos : ady_) {
            suma += static_cast<long long>(vecinos.size());
        }
        return suma / 2;
    }

    // Problema 1: conectividad y distancia minima en numero de aristas (BFS)
    int distancia_bfs(int origen, int destino) const {
        int n = num_vertices();
        if (origen < 0 || destino < 0 || origen >= n || destino >= n) return -1;
        if (origen == destino) return 0;

        std::vector<int> dist(n, -1);
        std::queue<int> cola;
        dist[origen] = 0;
        cola.push(origen);

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();

            for (int sig : ady_[actual]) {
                if (dist[sig] == -1) {
                    dist[sig] = dist[actual] + 1;
                    if (sig == destino) return dist[sig];
                    cola.push(sig);
                }
            }
        }
        return -1;
    }

    // Problema 2: componentes conexas usando BFS
    std::vector<int> tamanos_componentes() const {
        int n = num_vertices();
        std::vector<bool> visitado(n, false);
        std::vector<int> tamanos;

        for (int inicio = 0; inicio < n; ++inicio) {
            if (visitado[inicio]) continue;

            int tam = 0;
            std::queue<int> cola;
            visitado[inicio] = true;
            cola.push(inicio);

            while (!cola.empty()) {
                int actual = cola.front();
                cola.pop();
                ++tam;

                for (int sig : ady_[actual]) {
                    if (!visitado[sig]) {
                        visitado[sig] = true;
                        cola.push(sig);
                    }
                }
            }
            tamanos.push_back(tam);
        }

        std::sort(tamanos.rbegin(), tamanos.rend());
        return tamanos;
    }

    // Problema 3: puntos de articulacion usando el algoritmo de Tarjan
    // Nota: usamos DFS iterativo para evitar desbordamiento de pila (stack overflow)
    // cuando probemos grafos de 100.000 o 1.000.000 de nodos en Windows/C++.
    std::vector<int> puntos_articulacion() const {
        int n = num_vertices();
        std::vector<int> tin(n, -1);
        std::vector<int> low(n, -1);
        std::vector<bool> es_articulacion(n, false);
        int timer = 0;

        struct MarcoDFS {
            int u;
            int padre;
            std::size_t idx_vecino;
            int hijos_dfs;
        };

        for (int raiz = 0; raiz < n; ++raiz) {
            if (tin[raiz] != -1) continue;

            tin[raiz] = low[raiz] = timer++;
            std::vector<MarcoDFS> pila;
            pila.push_back({raiz, -1, 0, 0});

            while (!pila.empty()) {
                MarcoDFS& m = pila.back();
                int u = m.u;

                if (m.idx_vecino < ady_[u].size()) {
                    int v = ady_[u][m.idx_vecino++];
                    if (v == m.padre) {
                        continue;
                    }
                    if (tin[v] != -1) {
                        // Arista de retroceso (back-edge)
                        if (tin[v] < low[u]) {
                            low[u] = tin[v];
                        }
                    } else {
                        // Descendemos por el arbol DFS
                        tin[v] = low[v] = timer++;
                        ++m.hijos_dfs;
                        pila.push_back({v, u, 0, 0});
                    }
                } else {
                    // Terminamos de procesar vecinos de u: propagamos low hacia el padre
                    int hijo_terminado = u;
                    int padre_de_u = m.padre;
                    int hijos_de_u = m.hijos_dfs;
                    pila.pop_back();

                    if (!pila.empty()) {
                        MarcoDFS& p = pila.back();
                        if (low[hijo_terminado] < low[p.u]) {
                            low[p.u] = low[hijo_terminado];
                        }
                        if (p.padre != -1 && low[hijo_terminado] >= tin[p.u]) {
                            es_articulacion[p.u] = true;
                        }
                    } else if (padre_de_u == -1 && hijos_de_u > 1) {
                        es_articulacion[raiz] = true;
                    }
                }
            }
        }

        std::vector<int> resultado;
        for (int i = 0; i < n; ++i) {
            if (es_articulacion[i]) {
                resultado.push_back(i);
            }
        }
        return resultado;
    }

private:
    std::vector<std::vector<int>> ady_;
    std::unordered_map<Id, int> id_a_idx_;

    int obtener_o_crear_indice(Id id_raw, int max_nodos) {
        auto it = id_a_idx_.find(id_raw);
        if (it != id_a_idx_.end()) {
            return it->second;
        }
        if (max_nodos > 0 && static_cast<int>(ady_.size()) >= max_nodos) {
            return -1;
        }
        int nuevo_idx = static_cast<int>(ady_.size());
        id_a_idx_[id_raw] = nuevo_idx;
        ady_.emplace_back();
        return nuevo_idx;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: ./california <fichero_grafo> [max_nodos]\n";
        return 1;
    }

    try {
        std::string fichero = argv[1];
        int max_nodos = (argc >= 3) ? std::stoi(argv[2]) : -1;

        auto t0 = std::chrono::steady_clock::now();
        GrafoNoDirigido g(fichero, max_nodos);
        auto t1 = std::chrono::steady_clock::now();

        double ms_carga = std::chrono::duration<double, std::milli>(t1 - t0).count();
        std::cout << "Vertices cargados: " << g.num_vertices() << "\n";
        std::cout << "Aristas simples:   " << g.num_aristas() << "\n";
        std::cout << "Tiempo de carga:   " << ms_carga << " ms\n";

        if (g.num_vertices() >= 2) {
            auto tb0 = std::chrono::steady_clock::now();
            int d = g.distancia_bfs(0, g.num_vertices() - 1);
            auto tb1 = std::chrono::steady_clock::now();
            double ms_bfs = std::chrono::duration<double, std::milli>(tb1 - tb0).count();
            std::cout << "Distancia BFS (0 -> " << (g.num_vertices() - 1) << "): "
                      << d << " (" << ms_bfs << " ms)\n";
        }

        auto tc0 = std::chrono::steady_clock::now();
        auto comps = g.tamanos_componentes();
        auto tc1 = std::chrono::steady_clock::now();
        double ms_comp = std::chrono::duration<double, std::milli>(tc1 - tc0).count();

        std::cout << "Componentes conexas: " << comps.size() << " (" << ms_comp << " ms)\n";
        if (!comps.empty()) {
            std::cout << "Componente principal: " << comps.front() << " vertices\n";
        }

        auto ta0 = std::chrono::steady_clock::now();
        auto arts = g.puntos_articulacion();
        auto ta1 = std::chrono::steady_clock::now();
        double ms_art = std::chrono::duration<double, std::milli>(ta1 - ta0).count();

        std::cout << "Puntos de articulacion: " << arts.size() << " (" << ms_art << " ms)\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}