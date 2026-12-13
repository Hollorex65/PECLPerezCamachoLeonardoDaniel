#ifndef ARBOL_HPP
#define ARBOL_HPP

#include "NodoArbol.hpp"
#include <vector>

using namespace std; 

/* ABB de los pacientes en las habitaciones del postoperatorio.
 * La raiz es un paciente ficticio con habitacion 200: los de apendicitis (101-199) quedan
 * en el subarbol izquierdo y los de hernias (201-299) en el derecho, ordenados por habitacion.
 */
class Arbol
{
	public: 
		Arbol(); 
		~Arbol(); // limpia el arbol llamando a borrar()
		void insertar(Paciente p); //inserta ordenado por numero de habitacion 
		void insertarPacienteFicticio(); //crea la raiz ficticia (habitacion 200), no cuenta como paciente 
		void dibujar(); //dibuja el arbol en consola (esquema de la opcion M y U) 
		void borrar(); //vacia el arbol entero (libera todos los nodos) 
		int getLongitud(); //devuelve el numero de pacientes almacenados en el arbol 
		bool vacio(); //true si solo esta la raiz ficticia (o menos) 
		void mostrarApendicitis(); //opcion N: inorden del subarbol izquierdo (sin la raiz ficticia) 
		void mostrarHernias(); //opcion O: inorden del subarbol derecho (sin la raiz ficticia) 
		void mostrarInorden(); //opcion P: inorden completo 
		Paciente encontrarHabitacion(bool apendicitis, bool buscarMayor); //opcion Q: baja al minimo/maximo del subarbol que toca, sentinela si no hay 
		int contarImpares(); //opcion R: cuantos pacientes tienen habitacion impar 
		void mostrarHojas(); //opcion T: pacientes almacenados en nodos hoja 
		bool eliminar(int habitacion); //opcion U: elimina por habitacion, false si es la 200 o no existe 
		
	private: 
		pnodoAbb raiz; 
		int longitud; //actualizada en insertar/eliminar/borrar 
		
		pnodoAbb insertar(pnodoAbb nodo, Paciente p); 
		void inorden(pnodoAbb nodo); 
		pnodoAbb minimo(pnodoAbb nodo); 
		pnodoAbb maximo(pnodoAbb nodo); 
		int contarImpares(pnodoAbb nodo); 
		void mostrarHojas(pnodoAbb nodo); 
		bool existe(pnodoAbb nodo, int habitacion); 
		pnodoAbb eliminar(pnodoAbb nodo, int habitacion); 
		pnodoAbb borrarNodo(pnodoAbb nodo); 
		void anular(pnodoAbb nodo); 
		int altura(pnodoAbb nodo); 
		void dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int minPos, char linkChar); 
}; 

#endif // ARBOL_HPP
