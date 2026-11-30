
#include <iostream>
#include <string>

using namespace std;

struct Contacto {
    int id;
    string nombre;
    string telefono;
    string correo;
};


//Almacenamiento principal
//Arreglos Dinamicos 

class AgendaDinamica {
private:
    Contacto* arreglo;
    int capacidad;
    int cantidad;
    int siguienteId;

    void redimensionar(int nuevaCapacidad) {
        Contacto* nuevoArreglo = new Contacto[nuevaCapacidad];
        for (int i = 0; i < cantidad; i++) {
            nuevoArreglo[i] = arreglo[i];
        }
        delete[] arreglo;
        arreglo = nuevoArreglo;
        capacidad = nuevaCapacidad;
    }

public:
    AgendaDinamica(int capInicial = 4) {
        capacidad = (capInicial > 0) ? capInicial : 4;
        cantidad = 0;
        siguienteId = 1;
        arreglo = new Contacto[capacidad];
    }

    ~AgendaDinamica() {
        delete[] arreglo;
    }

    int getCantidad() const { return cantidad; }
    int getCapacidad() const { return capacidad; }
    Contacto* getArreglo() { return arreglo; }
    const Contacto* getArreglo() const { return arreglo; }

    Contacto agregar(const string& nombre, const string& telefono, const string& correo) {
        if (cantidad == capacidad) {
            redimensionar(capacidad * 2);
        }
        Contacto nuevo;
        nuevo.id = siguienteId++;
        nuevo.nombre = nombre;
        nuevo.telefono = telefono;
        nuevo.correo = correo;

        arreglo[cantidad] = nuevo;
        cantidad++;
        return nuevo;
    }

    bool eliminarPorIndice(int indice, Contacto& eliminado) {
        if (indice < 0 || indice >= cantidad) {
            return false;
        }
        eliminado = arreglo[indice];
        for (int i = indice; i < cantidad - 1; i++) {
            arreglo[i] = arreglo[i + 1];
        }
        cantidad--;
        return true;
    }

    void reemplazarDesdeLista(const Contacto* datos, int nuevaCantidad) {
        delete[] arreglo;
        capacidad = (nuevaCantidad > 4) ? nuevaCantidad * 2 : 4;
        cantidad = 0;
        arreglo = new Contacto[capacidad];

        for (int i = 0; i < nuevaCantidad; i++) {
            arreglo[i] = datos[i];
            if (datos[i].id >= siguienteId) {
                siguienteId = datos[i].id + 1;
            }
            cantidad++;
        }
    }

    void listar() const {
        if (cantidad == 0) {
            cout << "No hay contactos registrados en el arreglo principal.\n";
            return;
        }
        cout << "\n--- Los contactos registradosn son: (" << cantidad << " / capacidad. " << capacidad << ") ---\n";
        for (int i = 0; i < cantidad; i++) {
            cout << "[" << (i + 1) << "] ID: " << arreglo[i].id
                << " | Nombre: " << arreglo[i].nombre
                << " | Tel: " << arreglo[i].telefono
                << " | Correo: " << arreglo[i].correo << "\n";
        }
    }
};

//Eliminar contacto
//lista enlazada
struct NodoLista {
    Contacto dato;
    NodoLista* siguiente;
};

class ListaEliminacion {
private:
    NodoLista* cabeza;
    int tamano;

    void limpiar() {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            NodoLista* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        cabeza = nullptr;
        tamano = 0;
    }

public:
    ListaEliminacion() : cabeza(nullptr), tamano(0) {}

    ~ListaEliminacion() {
        limpiar();
    }

    void cargarDesdeArreglo(const Contacto* arr, int n) {
        limpiar();
        NodoLista* colaLocal = nullptr;
        for (int i = 0; i < n; i++) {
            NodoLista* nuevo = new NodoLista{ arr[i], nullptr };
            if (cabeza == nullptr) {
                cabeza = nuevo;
                colaLocal = nuevo;
            }
            else {
                colaLocal->siguiente = nuevo;
                colaLocal = nuevo;
            }
            tamano++;
        }
    }

    void mostrar() const {
        if (cabeza == nullptr) {
            cout << "No hay elementos en la lista.\n";
            return;
        }
        NodoLista* actual = cabeza;
        int pos = 1;
        cout << "\n--- Elementos de la lista ---\n";
        while (actual != nullptr) {
            cout << pos << ". ID: " << actual->dato.id
                << " | Nombre: " << actual->dato.nombre
                << " | Tel: " << actual->dato.telefono << "\n";
            actual = actual->siguiente;
            pos++;
        }
    }

    bool eliminarPorId(int idBuscado, Contacto& eliminado) {
        NodoLista* actual = cabeza;
        NodoLista* anterior = nullptr;

        while (actual != nullptr) {
            if (actual->dato.id == idBuscado) {
                eliminado = actual->dato;
                if (anterior == nullptr) {
                    cabeza = actual->siguiente;
                }
                else {
                    anterior->siguiente = actual->siguiente;
                }
                delete actual;
                tamano--;
                return true;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
        return false;
    }

    void exportarAArreglo(Contacto*& destino, int& outCantidad) const {
        outCantidad = tamano;
        if (tamano == 0) {
            destino = nullptr;
            return;
        }
        destino = new Contacto[tamano];
        NodoLista* actual = cabeza;
        int idx = 0;
        while (actual != nullptr) {
            destino[idx++] = actual->dato;
            actual = actual->siguiente;
        }
    }
};

//historial se realiza pila

struct NodoPila {
    string descripcion;
    NodoPila* siguiente;
};

class PilaHistorial {
private:
    NodoPila* tope;

public:
    PilaHistorial() : tope(nullptr) {}

    ~PilaHistorial() {
        while (tope != nullptr) {
            NodoPila* temp = tope;
            tope = tope->siguiente;
            delete temp;
        }
    }

    void push(const string& operacion) {
        NodoPila* nuevo = new NodoPila{ operacion, tope };
        tope = nuevo;
    }

    void mostrarInverso() const {
        if (tope == nullptr) {
            cout << "El historial de operaciones esta vacio.\n";
            return;
        }
        cout << "\n--- HISTORIAL ---\n";
        NodoPila* actual = tope;
        int num = 1;
        while (actual != nullptr) {
            cout << num << ". " << actual->descripcion << "\n";
            actual = actual->siguiente;
            num++;
        }
    }
};

//Contactos nuevos pendientes 

struct NodoCola {
    Contacto dato;
    NodoCola* siguiente;
};

class ColaPendientes {
private:
    NodoCola* frente;
    NodoCola* fondo;
    int cantidad;

public:
    ColaPendientes() : frente(nullptr), fondo(nullptr), cantidad(0) {}

    ~ColaPendientes() {
        while (frente != nullptr) {
            NodoCola* temp = frente;
            frente = frente->siguiente;
            delete temp;
        }
        fondo = nullptr;
        cantidad = 0;
    }

    bool estaVacia() const {
        return frente == nullptr;
    }

    void encolar(const string& nombre, const string& telefono, const string& correo) {
        Contacto c{ 0, nombre, telefono, correo };
        NodoCola* nuevo = new NodoCola{ c, nullptr };
        if (fondo == nullptr) {
            frente = nuevo;
            fondo = nuevo;
        }
        else {
            fondo->siguiente = nuevo;
            fondo = nuevo;
        }
        cantidad++;
    }

    bool desencolar(Contacto& sacado) {
        if (frente == nullptr) {
            return false;
        }
        NodoCola* temp = frente;
        sacado = temp->dato;
        frente = frente->siguiente;
        if (frente == nullptr) {
            fondo = nullptr;
        }
        delete temp;
        cantidad--;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) {
            cout << "No hay contactos pendientes.\n";
            return;
        }
        cout << "\n---  CONTACTOS PENDIENTES (" << cantidad << ") ---\n";
        NodoCola* actual = frente;
        int pos = 1;
        while (actual != nullptr) {
            cout << pos << ". Nombre: " << actual->dato.nombre
                << " | Tel: " << actual->dato.telefono
                << " | Correo: " << actual->dato.correo << "\n";
            actual = actual->siguiente;
            pos++;
        }
    }
};

//Busqueda de contactos
//arbol binario
struct NodoBST {
    Contacto dato;
    NodoBST* izq;
    NodoBST* der;
};

class ArbolBST {
private:
    NodoBST* raiz;

    NodoBST* insertarRec(NodoBST* nodo, const Contacto& c) {
        if (nodo == nullptr) {
            return new NodoBST{ c, nullptr, nullptr };
        }
        if (c.nombre < nodo->dato.nombre) {
            nodo->izq = insertarRec(nodo->izq, c);
        }
        else {
            nodo->der = insertarRec(nodo->der, c);
        }
        return nodo;
    }

    void inordenRec(NodoBST* nodo) const {
        if (nodo == nullptr) return;
        inordenRec(nodo->izq);
        cout << " - " << nodo->dato.nombre
            << " | Tel: " << nodo->dato.telefono
            << " | Correo: " << nodo->dato.correo << "\n";
        inordenRec(nodo->der);
    }

    void preordenRec(NodoBST* nodo) const {
        if (nodo == nullptr) return;
        cout << " - " << nodo->dato.nombre
            << " | Tel: " << nodo->dato.telefono
            << " | Correo: " << nodo->dato.correo << "\n";
        preordenRec(nodo->izq);
        preordenRec(nodo->der);
    }

    void destruirRec(NodoBST* nodo) {
        if (nodo == nullptr) return;
        destruirRec(nodo->izq);
        destruirRec(nodo->der);
        delete nodo;
    }

public:
    ArbolBST() : raiz(nullptr) {}

    ~ArbolBST() {
        destruirRec(raiz);
    }

    void construirDesdeArreglo(const Contacto* arr, int n) {
        destruirRec(raiz);
        raiz = nullptr;
        for (int i = 0; i < n; i++) {
            raiz = insertarRec(raiz, arr[i]);
        }
    }

    void mostrarInorden() const {
        if (raiz == nullptr) {
            cout << "El arbol BST esta vacio.\n";
            return;
        }
        cout << "\n--- RECORRIDO INORDEN (POR NOMBRE) ---\n";
        inordenRec(raiz);
    }

    void mostrarPreorden() const {
        if (raiz == nullptr) {
            cout << "El arbol BST esta vacio.\n";
            return;
        }
        cout << "\n--- RECORRIDO PREORDEN (POR NOMBRE) ---\n";
        preordenRec(raiz);
    }
};

//Busqueda y orden algoritmo

Contacto* clonarArreglo(const Contacto* origen, int n) {
    if (n <= 0) return nullptr;
    Contacto* copia = new Contacto[n];
    for (int i = 0; i < n; i++) {
        copia[i] = origen[i];
    }
    return copia;
}

// Metodo de orden 1: Burbuja por nombre
void ordenarBurbujaPorNombre(Contacto* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].nombre > arr[j + 1].nombre) {
                Contacto temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Metodo de orden 2: Seleccion por telefono
void ordenarSeleccionPorTelefono(Contacto* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int indiceMin = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].telefono < arr[indiceMin].telefono) {
                indiceMin = j;
            }
        }
        if (indiceMin != i) {
            Contacto temp = arr[i];
            arr[i] = arr[indiceMin];
            arr[indiceMin] = temp;
        }
    }
}

// Busqueda 1: Secuencial por nombre o telefono
int busquedaSecuencial(const Contacto* arr, int n, const string& criterio, bool porNombre) {
    for (int i = 0; i < n; i++) {
        if (porNombre && arr[i].nombre == criterio) {
            return i;
        }
        if (!porNombre && arr[i].telefono == criterio) {
            return i;
        }
    }
    return -1;
}

// Busqueda 2: Binaria sobre arreglo previamente ordenado por nombre o telefono
int busquedaBinaria(const Contacto* arrOrdenado, int n, const string& criterio, bool porNombre) {
    int izq = 0;
    int der = n - 1;

    while (izq <= der) {
        int medio = izq + (der - izq) / 2;
        string actual = porNombre ? arrOrdenado[medio].nombre : arrOrdenado[medio].telefono;

        if (actual == criterio) {
            return medio;
        }
        else if (actual < criterio) {
            izq = medio + 1;
        }
        else {
            der = medio - 1;
        }
    }
    return -1;
}

void imprimirContacto(const Contacto& c) {
    cout << "Encontrado -> ID: " << c.id
        << " | Nombre: " << c.nombre
        << " | Tel: " << c.telefono
        << " | Correo: " << c.correo << "\n";
}



// ==============MENU PRINCIPAL==============


void limpiarBuffer() {
    cin.clear();
}
int main()
{
    AgendaDinamica agenda;
    ListaEliminacion listaElim;
    PilaHistorial historial;
    ColaPendientes colaPendientes;
    ArbolBST arbolContactos;

    int opcion = -1;

    do {
        cout << "\n==============================================\n";
        cout << "       GESTION  DE CONTACTOS                  \n";
        cout << "==============================================\n";
        cout << "1. Agregar contacto\n";
        cout << "2. Listar contactos (Ordenar por nombre o tel)\n";
        cout << "3. Buscar contacto \n";
        cout << "4. Eliminar contacto\n";
        cout << "5. Ver historial de operaciones \n";
        cout << "6. Agregar lista a  contacto pendiente \n";
        cout << "7. Transferir cola pendiente al arreglo principal\n";
        cout << "8. Ver arbol BST de contactos (Preorden / Inorden)\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            limpiarBuffer();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida.\n";
            continue;
        }
        cin.ignore(1000, '\n');

        switch (opcion) {
        case 1: {
            string nombre, telefono, correo;
            cout << "Nombre: ";
            cin >> nombre;
            cout << "Telefono: ";
            cin >> telefono;
            cout << "Correo: ";
            cin >> correo;

            Contacto creado = agenda.agregar(nombre, telefono, correo);
            historial.push("AGREGAR -> ID " + to_string(creado.id) + " (" + creado.nombre + ")");
            cout << "Contacto agregado correctamente.\n";
            break;
        }

        case 2: {
            int n = agenda.getCantidad();
            if (n == 0) {
                cout << "No hay contactos para listar.\n";
                break;
            }
            int tipoOrd = 0;
            cout << "Ordenar por: 1. Nombre | 2. Telefono  | 3. Sin ordenar: ";
            cin >> tipoOrd;
            cin.ignore(1000, '\n');

            Contacto* copia = clonarArreglo(agenda.getArreglo(), n);
            if (tipoOrd == 1) {
                ordenarBurbujaPorNombre(copia, n);
                cout << "\n--- LISTADO ORDENADO POR NOMBRE  ---\n";
            }
            else if (tipoOrd == 2) {
                ordenarSeleccionPorTelefono(copia, n);
                cout << "\n--- LISTADO ORDENADO POR TELEFONO  ---\n";
            }
            else {
                cout << "\n--- LISTADO EN ORDEN DE INSERCION ---\n";
            }

            for (int i = 0; i < n; i++) {
                cout << "[" << (i + 1) << "] ID: " << copia[i].id
                    << " | Nombre: " << copia[i].nombre
                    << " | Tel: " << copia[i].telefono
                    << " | Correo: " << copia[i].correo << "\n";
            }
            delete[] copia;
            break;
        }
        case 3: {
            int n = agenda.getCantidad();
            if (n == 0) {
                cout << "No hay contactos para buscar.\n";
                break;
            }
            int alg = 0, campo = 0;
            string valor;
            cout << "Algoritmo: 1. Secuencial | 2. Binaria: ";
            cin >> alg;
            cout << "Buscar por: 1. Nombre | 2. Telefono: ";
            cin >> campo;
            cout << "Valor a buscar: ";
            cin >> valor;
            cin.ignore(1000, '\n');

            bool porNombre = (campo == 1);
            if (alg == 1) {
                int pos = busquedaSecuencial(agenda.getArreglo(), n, valor, porNombre);
                if (pos != -1) {
                    imprimirContacto(agenda.getArreglo()[pos]);
                }
                else {
                    cout << "Contacto no encontrado con busqueda secuencial.\n";
                }
            }
            else if (alg == 2) {
                Contacto* ordenada = clonarArreglo(agenda.getArreglo(), n);
                if (porNombre) {
                    ordenarBurbujaPorNombre(ordenada, n);
                }
                else {
                    ordenarSeleccionPorTelefono(ordenada, n);
                }
                int pos = busquedaBinaria(ordenada, n, valor, porNombre);
                if (pos != -1) {
                    imprimirContacto(ordenada[pos]);
                }
                else {
                    cout << "Contacto no encontrado con busqueda binaria.\n";
                }
                delete[] ordenada;
            }
            else {
                cout << "Algoritmo no valido.\n";
            }
            break;
        }

        case 4: {
            if (agenda.getCantidad() == 0) {
                cout << "No hay contactos para eliminar.\n";
                break;
            }
            listaElim.cargarDesdeArreglo(agenda.getArreglo(), agenda.getCantidad());
            listaElim.mostrar();

            int idEliminar = 0;
            cout << "Ingrese el ID del contacto a eliminar: ";
            cin >> idEliminar;
            cin.ignore(1000, '\n');

            Contacto eliminado;
            if (listaElim.eliminarPorId(idEliminar, eliminado)) {
                Contacto* nuevoArr = nullptr;
                int nuevaCant = 0;
                listaElim.exportarAArreglo(nuevoArr, nuevaCant);
                agenda.reemplazarDesdeLista(nuevoArr, nuevaCant);
                delete[] nuevoArr;

                historial.push("ELIMINAR -> ID " + to_string(eliminado.id) + " (" + eliminado.nombre + ")");
                cout << "Contacto eliminado.\n";
            }
            else {
                cout << "No se encontro un contacto con ese ID en la lista.\n";
            }
            break;
        }
        case 5: {
            historial.mostrarInverso();
            break;
        }
        case 6: {
            string nombre, telefono, correo;
            cout << "Nombre pendiente: ";
            cin >> nombre;
            cout << "Telefono pendiente: ";
            cin >> telefono;
            cout << "Correo pendiente: ";
            cin >> correo;

            colaPendientes.encolar(nombre, telefono, correo);
            colaPendientes.mostrar();
            cout << "Contacto esta en la lista como pendiente.\n";
            break;
        }
        case 7: {
            if (colaPendientes.estaVacia()) {
                cout << "La lista de contactos pendientes esta vacia.\n";
                break;
            }
            int transferidos = 0;
            Contacto pend;
            while (colaPendientes.desencolar(pend)) {
                Contacto agregado = agenda.agregar(pend.nombre, pend.telefono, pend.correo);
                historial.push("TRANSFERIR COLA -> ID " + to_string(agregado.id) + " (" + agregado.nombre + ")");
                transferidos++;
            }
            cout << "Se transfirieron " << transferidos << " contacto(s) al arreglo principal.\n";
            break;
        }
        case 8: {
            if (agenda.getCantidad() == 0) {
                cout << "No hay contactos para construir el arbol BST.\n";
                break;
            }
            arbolContactos.construirDesdeArreglo(agenda.getArreglo(), agenda.getCantidad());

            int rec = 0;
            cout << "Recorrido: 1. Inorden | 2. Preorden: ";
            cin >> rec;
            cin.ignore(1000, '\n');

            if (rec == 1) {
                arbolContactos.mostrarInorden();
            }
            else if (rec == 2) {
                arbolContactos.mostrarPreorden();
            }
            else {
                cout << "Opcion de recorrido no valida.\n";
            }
            break;
        }
        case 0: {
            cout << "Saliendo del gestor de agenda...\n";
            break;
        }
        default: {
            cout << "Opcion fuera de rango.\n";
            break;
        }
        }
    } while (opcion != 0);

    return 0;
}
    





