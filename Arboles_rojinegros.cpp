#include <iostream>
#include <fstream>
#include <limits>
using namespace std;

enum Color { ROJO, NEGRO };

struct Nodo {
    int dato;
    Color color;
    Nodo *izq, *der, *padre;

    Nodo(int valor)
        : dato(valor), color(ROJO), izq(nullptr), der(nullptr), padre(nullptr) {}
};

class ArbolRojoNegro {
private:
    Nodo* raiz;
    void cambiar_izquierda(Nodo*& x) {
        Nodo* y = x->der;
        x->der = y->izq;
        if (y->izq != nullptr) //Si el nodo que está a la izquierda de y no es nulo, el padre
            y->izq->padre = x; // El padre del nodo izquierdo de y ahora es x.

        y->padre = x->padre; //Ahora el padre de y será el padre de x.
        if (x->padre == nullptr)
            raiz = y; //y es la raiz si su padre es nulo
        else if (x == x->padre->izq) //si x está a la izquierda de su padre, ahora su lugar lo tomará y.
            x->padre->izq = y;
        else
            x->padre->der = y;// Si no, y tomará el lugar derecho.

        y->izq = x; // x pasa a la izquierda de y e y pasa a ser padre de x.
        x->padre = y;
    }

    void cambiar_derecha(Nodo*& y) { //lo mismo que con izq, solo que hacia la derecha.
        Nodo* x = y->izq;
        y->izq = x->der;
        if (x->der != nullptr)
            x->der->padre = y;

        x->padre = y->padre;
        if (y->padre == nullptr)
            raiz = x;
        else if (y == y->padre->izq)
            y->padre->izq = x;
        else
            y->padre->der = x;

        x->der = y;
        y->padre = x;
    }

  
    void balancear_insertado(Nodo*& nodo) {
        Nodo* padre = nullptr; // Variables locales 
        Nodo* abuelo = nullptr;

        while (nodo != raiz && nodo->color == ROJO && nodo->padre->color == ROJO) { //Mientras el nuevo sea diferente a la raiz, el color sea rojo y su padre también.
            padre = nodo->padre; //El padre será el padre de nuevo y abuelo el abuelo de nuevo.
            abuelo = padre->padre;

            if (padre == abuelo->izq) { //Si Padre apunta a la izquierda de abuelo, se crea el nodo "tio" el cual apunta a la derecha de abuelo
                Nodo* tio = abuelo->der;

                if (tio != nullptr && tio->color == ROJO) { //Si tio no es un nulo y su color es rojo, el color de abuelo es ahora rojo, de padre negro y de tio negro.
                    abuelo->color = ROJO;
                    padre->color = NEGRO;
                    tio->color = NEGRO;  //Nuevo pasa a ser abuelo.
                    nodo = abuelo;
                } else {
                    if (nodo == padre->der) { //En cambio, si el nodo nuevo apunta a la derecha del padre
                        cambiar_izquierda(padre); //Se pasa al lado izquierdo el nodo padre
                        nodo = padre;//Nuevo pasa a ser padre
                        padre = nodo->padre; //y padre pasa a ser el nodo padre de nuevo, siendo el "abuelo"
                    }
                    cambiar_derecha(abuelo); //Se pasa a la derecha 
                    swap(padre->color, abuelo->color); //Intercambia los valores de çolor de padre a abuelo y de abuelo a padre.
                    nodo = padre;//Nuevo pasa a ser padre
                }
            } else {
                Nodo* tio = abuelo->izq;
                if (tio != nullptr && tio->color == ROJO) {
                    abuelo->color = ROJO;
                    padre->color = NEGRO;
                    tio->color = NEGRO;
                    nodo = abuelo;
                } else {
                    if (nodo == padre->izq) {
                        cambiar_derecha(padre);
                        nodo = padre;
                        padre = nodo->padre;
                    }
                    cambiar_izquierda(abuelo);
                    swap(padre->color, abuelo->color);
                    nodo = padre;
                }
            }
        }
        raiz->color = NEGRO; //La raiz siempre es negro
    }


    void balancear_eliminado(Nodo* x) {
        while (x != raiz && (x == nullptr || x->color == NEGRO)) { //Mientras x sea diferente a la raiz y no sea nulo o sea color negro.
            if (x == x->padre->izq) { // si x esta a la izquierda del padre
                Nodo* w = x->padre->der; //toma a lo que esté en la derecha del padre de x
                if (w->color == ROJO) { //si es rojo, que sea negro y el padre de x sea ahora rojo
                    w->color = NEGRO;
                    x->padre->color = ROJO;
                    cambiar_izquierda(x->padre); //Se cambia de lugar a la izquierda al padre de x.
                    w = x->padre->der;
                }

                if ((w->izq == nullptr || w->izq->color == NEGRO) &&
                    (w->der == nullptr || w->der->color == NEGRO)) {  //Si a la izquierda de w no hay nulo o negro, y a la derecha no sea nulo o negro, w pasa a ser rojo
                    w->color = ROJO;
                    x = x->padre; // x pasa a ser padre
                } else {
                    if (w->der == nullptr || w->der->color == NEGRO) { //Si a la derecha de w no hay nulo o negro 
                        if (w->izq != nullptr) //Si a la izquierda de w no hay nulo, el color de su izquierda ahora es negro
                            w->izq->color = NEGRO;
                        w->color = ROJO;
                        cambiar_derecha(w);//Si no se cumplen las anteriores, su color será rojo y se moverá a la derecha
                        w = x->padre->der;
                    }
                    w->color = x->padre->color; //w pasa a ser del color del padre de x y el color del padre de x pasa a ser negro.
                    x->padre->color = NEGRO;
                    if (w->der != nullptr) //Si a la derecha de w no hay un nulo, el color de ese nodo será negro y se mueve a la izquierda el padre de x
                        w->der->color = NEGRO;
                    cambiar_izquierda(x->padre);
                    x = raiz; //x pasa a ser la raiz
                }
            } else { //Lo mismo pero hacia la izquierda
                Nodo* w = x->padre->izq;
                if (w->color == ROJO) {
                    w->color = NEGRO;
                    x->padre->color = ROJO;
                    cambiar_derecha(x->padre);
                    w = x->padre->izq;
                }

                if ((w->izq == nullptr || w->izq->color == NEGRO) &&
                    (w->der == nullptr || w->der->color == NEGRO)) {
                    w->color = ROJO;
                    x = x->padre;
                } else {
                    if (w->izq == nullptr || w->izq->color == NEGRO) {
                        if (w->der != nullptr)
                            w->der->color = NEGRO;
                        w->color = ROJO;
                        cambiar_izquierda(w);
                        w = x->padre->izq;
                    }
                    w->color = x->padre->color;
                    x->padre->color = NEGRO;
                    if (w->izq != nullptr)
                        w->izq->color = NEGRO;
                    cambiar_derecha(x->padre);
                    x = raiz;
                }
            }
        }
        if (x != nullptr)
            x->color = NEGRO;
    }


    Nodo* minimo(Nodo* nodo) { //Nodo que nos busca y retorna el valor mínimo en el árbol, que siempre está a la izquierda de su padre.
        while (nodo->izq != nullptr)
            nodo = nodo->izq;
        return nodo;
    }

    void transplantar(Nodo* u, Nodo* v) {//Función que nos ayuda a desligar un nodo del árbol, se busca eliminar u y sea reemplazado por v.
        if (u->padre == nullptr) //Si u no tiene padre, v será la raiz
            raiz = v;
        else if (u == u->padre->izq) //Si u está a la izquierda de su padre, v estará allí y lo mismo con la derecha
            u->padre->izq = v;
        else
            u->padre->der = v;

        if (v != nullptr) //Si v no es un nulo, el padre se u será el padre de v.
            v->padre = u->padre;
    }

    Nodo* buscar(Nodo* nodo, int valor) { //Función que nos ayuda a buscar un nodo en específico 
        if (nodo == nullptr || nodo->dato == valor) //Si el nodo está vacío o el dato del nodo es igual al valor ingresado, retorna nodo
            return nodo;
        if (valor < nodo->dato) //Si el valor es menor al dato del nodo, llámese a sí misma pero hacia la izquierda del nodo
            return buscar(nodo->izq, valor);
        return buscar(nodo->der, valor); //Si no es ninguna, busque a la derecha del nodo
    }

    void inorder(Nodo* nodo) { //Imprime el arbol con el método in order
        if (nodo == nullptr)
            return;
        inorder(nodo->izq);
        cout << nodo->dato << " (" << (nodo->color == ROJO ? "R" : "N") << ") ";
        inorder(nodo->der);
    }

public:
    ArbolRojoNegro() : raiz(nullptr) {}

    void insertar(int valor) {
        Nodo* nuevo = new Nodo(valor);
        Nodo* y = nullptr; //Variables locales
        Nodo* x = raiz; // X apunta a la raiz del arbol

        while (x != nullptr) { //Mientras la raiz no esté vacía
            y = x; //Guardamos x en y, su apunte y valores
            if (nuevo->dato < x->dato)
                x = x->izq;
            else
                x = x->der; // Ahora X apunta a lo que estaba a su izquierda y el nodo central pasa a ser y
        }
        // Esto es lo que modifica el arbol, ya se da la ubicación de "nuevo".
        nuevo->padre = y; //Si la raiz está vacía, nuevo apunta a su padre y se guarda en y, es decir, y es un puntero que apunta al padre de nuevo
        if (y == nullptr)//Si el padre de nuevo está vacío, es decir, en la estructura no hay ramas(no pueden existir sin padre) nuevo es la raíz.
            raiz = nuevo;
        else if (nuevo->dato < y->dato) // Si el valor dentro de nuevo es menor que el valor dentro de su propio padre, nuevo pasa a apuntar a la izquierda de su padre.
            y->izq = nuevo;//Hace que lo que está a ese costado de y (padre) pase a ser lo que hay en nuevo, valores, direcciones, etc.
        else
            y->der = nuevo;

        if (nuevo->padre == nullptr) { //Esto es lo mismo que decir si y=null, su color es negro, ya que todas las raices lo son (lo pongo así ya que poner y=nullptr me da error)
            nuevo->color = NEGRO; //Asigna el color negro
            return;
        }

        if (nuevo->padre->padre == nullptr) //Si el padre del padre (abuelo) del nodo nuevo es nulo, salir de la función, ya que ya estaría todo bien agregado.
                                            //y tiene que ver con la linea siguiente, ya que después del balanceo es que todo está bien.
            return;

        balancear_insertado(nuevo); //LLamamos al balanceo
    }
    //muestra en términal el árbol inorder
    void mostrarInOrder() {
        inorder(raiz);
        cout << endl;
    }
    //Función para eliminar un nodo
    void eliminar(int valor) {
        Nodo* z = buscar(raiz, valor);
        if (z == nullptr) { //Si z es un nulo, no existe el valor buscado
            cout << "Valor " << valor << " no encontrado." << endl;
            return;
        }

        Nodo* y = z;
        Nodo* x;
        Color colorOriginal = y->color;
        //Funciones que una vez el nodo desligado, suplantan al nodo con su valor correcto
        if (z->izq == nullptr) {
            x = z->der;
            transplantar(z, z->der);
        } else if (z->der == nullptr) {
            x = z->izq;
            transplantar(z, z->izq);
        } else {
            y = minimo(z->der);
            colorOriginal = y->color;
            x = y->der;

            if (y->padre == z) {
                if (x != nullptr)
                    x->padre = y;
            } else {
                transplantar(y, y->der);
                y->der = z->der;
                y->der->padre = y;
            }

            transplantar(z, y);
            y->izq = z->izq;
            y->izq->padre = y;
            y->color = z->color;
        }

        delete z; //Borra el nodo transplantado
        if (colorOriginal == NEGRO)
            balancear_eliminado(x); //Para casos de que el nodo sea negro, es más cauteloso
    }
};


double validar(const string& mensaje, const string& error);
void menu();
int main() {
    menu();
}
void menu(){
    ArbolRojoNegro arbol;
    cout << "*** Sistema de Arboles Rojo-Negros ***"<<endl;
    cout << "Seleccione una opcion: "<<endl<<"1. Insertar un número"<<endl<<"2. Eliminar un numero"<<endl<<"3. Mostrar arbol (In-order)"<<endl<<"4. Salir"<<endl;
    bool bucle =true;
    bool vacio=true;
    int eleccion;
    while (bucle){
    eleccion= validar("Opcion: ", "Error: debe ingresar un número.");
    switch (eleccion)
    {
    case 1:{
        vacio=false;
        cout << "Ingrese el valor numerico que desea insertar en el arbol: ";
        int valor = 0;
        cin>> valor;
        arbol.insertar(valor);
        cout << "Numero "<<valor<< " insertado"<<endl;
        break;}
    case 2:{
        cout << "Ingrese el valor numerico que desea eliminar en el arbol: ";
        int valor_e = 0;
        cin>> valor_e;
        arbol.eliminar(valor_e);
        cout << "Numero "<<valor_e<< " eliminado"<<endl;
        break;}
    case 3:{
        if (vacio){
            cout << "El arbol esta vacio "<<endl;
        }
        else{
            cout << "El arbol utilizando el metodo In-order es: "<<endl;
            arbol.mostrarInOrder();

        }
    break;}



    case 4:
        bucle =false;
        cout<<"Hasta pronto";
        break;
    default:
        cout <<"Ingrese solo una de las dos opciones mostradas"<<endl;
        break;
    }}


}

double validar(const string& mensaje, const string& error) {
    double valor;
    bool valor_bueno = false;

    while (!valor_bueno) {
        cout << mensaje;
        cin >> valor;

        if (cin.fail()) {
            cout << error << endl;
            cin.clear(); // limpiar el estado de error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // descartar lo malo
        } else {
            valor_bueno = true;
        }
    }

    return valor;
}