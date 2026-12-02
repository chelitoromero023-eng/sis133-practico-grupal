#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Colores ANSI para la terminal
const string RESET   = "\033[0m";
const string VERDE   = "\033[32m";
const string AMARILLO = "\033[33m";
const string ROJO    = "\033[31m";
const string CIAN    = "\033[36m";
const string NEGRITA = "\033[1m";

struct ClaveSlot {
    int indice;
    int generacion;
};

struct Slot {
    string valor;
    int generacion = 1;
    bool ocupado = false;
};

class SlotMap {
private:
    vector<Slot> slots;
    vector<int> libres;

public:
    ClaveSlot insertar(const string& valor) {
        int idx;
        if (!libres.empty()) {
            idx = libres.back();
            libres.pop_back();
            slots[idx].valor = valor;
            slots[idx].ocupado = true;
            cout << VERDE << "[INSERTAR - REUSO]" << RESET
                 << " Valor=\"" << valor << "\" en slot " << idx
                 << " (gen=" << slots[idx].generacion << ")" << endl;
        } else {
            idx = static_cast<int>(slots.size());
            Slot nuevo;
            nuevo.valor = valor;
            nuevo.generacion = 1;
            nuevo.ocupado = true;
            slots.push_back(nuevo);
            cout << VERDE << "[INSERTAR - NUEVO]" << RESET
                 << " Valor=\"" << valor << "\" en slot " << idx
                 << " (gen=" << slots[idx].generacion << ")" << endl;
        }
        return {idx, slots[idx].generacion};
    }

    bool obtener(ClaveSlot clave, string& salida) const {
        if (clave.indice < 0 || clave.indice >= static_cast<int>(slots.size())) {
            cout << ROJO << "[OBTENER - ERROR]" << RESET
                 << " Índice " << clave.indice << " fuera de rango." << endl;
            return false;
        }

        const Slot& s = slots[clave.indice];
        if (!s.ocupado || s.generacion != clave.generacion) {
            cout << AMARILLO << "[OBTENER - INVÁLIDA]" << RESET
                 << " Clave obsoleta (slot=" << clave.indice
                 << ", gen_clave=" << clave.generacion
                 << ", gen_actual=" << s.generacion << ")" << endl;
            return false;
        }

        salida = s.valor;
        cout << CIAN << "[OBTENER - OK]" << RESET
             << " Slot " << clave.indice << " (gen=" << clave.generacion
             << ") -> \"" << salida << "\"" << endl;
        return true;
    }

    bool borrar(ClaveSlot clave) {
        if (clave.indice < 0 || clave.indice >= static_cast<int>(slots.size())) {
            cout << ROJO << "[BORRAR - ERROR]" << RESET
                 << " Índice " << clave.indice << " inválido." << endl;
            return false;
        }

        Slot& s = slots[clave.indice];
        if (!s.ocupado || s.generacion != clave.generacion) {
            cout << AMARILLO << "[BORRAR - OMITIDO]" << RESET
                 << " La clave ya no es válida." << endl;
            return false;
        }

        cout << AMARILLO << "[BORRAR]" << RESET
             << " Eliminando \"" << s.valor << "\" del slot " << clave.indice
             << " (gen " << s.generacion << " -> " << (s.generacion + 1) << ")" << endl;

        s.valor.clear();
        s.ocupado = false;
        s.generacion++;
        libres.push_back(clave.indice);
        return true;
    }

    void mostrar_estado() const {
        cout << "\n" << NEGRITA << "--- Estado del SlotMap ---" << RESET << endl;
        for (size_t i = 0; i < slots.size(); ++i) {
            cout << "  Slot [" << i << "] | gen=" << slots[i].generacion << " | ";
            if (slots[i].ocupado) {
                cout << VERDE << "OCUPADO" << RESET << " (\"" << slots[i].valor << "\")";
            } else {
                cout << ROJO << "LIBRE" << RESET;
            }
            cout << endl;
        }
        cout << "--------------------------\n" << endl;
    }
};

int main() {
    SlotMap mapa;

    ClaveSlot k1 = mapa.insertar("Jugador_A");
    ClaveSlot k2 = mapa.insertar("Enemigo_B");
    ClaveSlot k3 = mapa.insertar("Escudo_C");

    mapa.mostrar_estado();

    string val;
    mapa.obtener(k2, val);

    // Borramos el slot 1 (k2) y luego insertamos un nuevo elemento que reutilizará el slot 1
    mapa.borrar(k2);
    mapa.obtener(k2, val); // Debe fallar por generación antigua

    ClaveSlot k4 = mapa.insertar("Pocion_D");
    mapa.obtener(k4, val); // Debe funcionar con la nueva generación
    mapa.obtener(k2, val); // Sigue fallando aunque el índice sea el mismo

    mapa.mostrar_estado();
    (void)k1;
    (void)k3;
    return 0;
}
