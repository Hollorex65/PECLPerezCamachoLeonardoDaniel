#include "Arbol.hpp"
#include <iostream>

using namespace std;

Arbol::Arbol()
{
	raiz = NULL; 
	longitud = 0; 
}

void Arbol::insertar(Paciente p)
{
	raiz = insertar(raiz, p); 
	longitud++; 
}

pnodoAbb Arbol::insertar(pnodoAbb nodo, Paciente p)
{
	//ABB ordenado por numero de habitacion: los de apendicitis (101-199) cuelgan a la izquierda
	//de la raiz ficticia (200) y los de hernias (201-299) a la derecha 
	if(nodo == NULL)
		return new NodoArbol(p); 
	if(p.getHabitacion() < nodo->valor.getHabitacion())
		nodo->izq = insertar(nodo->izq, p); 
	else
		nodo->der = insertar(nodo->der, p); 
	return nodo; 
}

void Arbol::insertarPacienteFicticio()
{
	//raiz ficticia del postoperatorio: habitacion 200 (no cuenta como paciente, no suma longitud) 
	Paciente ficticio = Paciente(); 
	ficticio.setHabitacion(200); 
	ficticio.setId(0); 
	raiz = new NodoArbol(ficticio); 
}

void Arbol::dibujar()
{
	//mismo esquema que el ejemplo ABB, imprimiendo el numero de habitacion de cada nodo 
	int h = altura(raiz); 
	vector<string> output(h), linkAbove(h); 
	dibujarNodo(output, linkAbove, raiz, 0, 5, ' '); 

	for(int i = 1; i < h; i++) {
		for(int j = 0; j < (int)linkAbove[i].size(); j++) {
			if(linkAbove[i][j] != ' ') {
				int size = output[i - 1].size(); 
				if(size < j + 1)
					output[i - 1] += string(j + 1 - size, ' '); 
				int jj = j; 
				if(linkAbove[i][j] == 'L') {
					while(output[i - 1][jj] == ' ')
						jj++; 
					for(int k = j + 1; k < jj - 1; k++)
						output[i - 1][k] = '_'; 
				} else if(linkAbove[i][j] == 'R') {
					while(output[i - 1][jj] == ' ')
						jj--; 
					for(int k = j - 1; k > jj + 1; k--)
						output[i - 1][k] = '_'; 
				}
				linkAbove[i][j] = '|'; 
			}
		}
	}

	cout << '\n' << '\n'; 
	for(int i = 0; i < h; i++) {
		if(i)
			cout << linkAbove[i] << '\n'; 
		cout << output[i] << '\n'; 
	}
	cout << '\n' << '\n'; 
}

int Arbol::altura(pnodoAbb nodo)
{
	if(nodo == NULL)
		return 0; 
	int altura_izq = altura(nodo->izq); 
	int altura_der = altura(nodo->der); 
	if(altura_izq > altura_der)
		return 1 + altura_izq; 
	return 1 + altura_der; 
}

void Arbol::dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int p, char linkChar)
{
	if(nodo == NULL)
		return; 

	int h = output.size(); 
	string SP = " "; 

	if(p < 0) {
		string extra(-p, ' '); 
		for(int i = 0; i < (int)output.size(); i++)
			if(!output[i].empty())
				output[i] = extra + output[i]; 
		for(int i = 0; i < (int)linkAbove.size(); i++)
			if(!linkAbove[i].empty())
				linkAbove[i] = extra + linkAbove[i]; 
	}
	if(nivel < h - 1)
		p = max(p, (int)output[nivel + 1].size()); 
	if(nivel > 0)
		p = max(p, (int)output[nivel - 1].size()); 
	p = max(p, (int)output[nivel].size()); 

	if(nodo->izq) {
		//en el arbol imprimimos el numero de habitacion del paciente
		int habitacion = nodo->izq->valor.getHabitacion(); 
		string izqdato = SP + to_string(habitacion) + SP; 
		dibujarNodo(output, linkAbove, nodo->izq, nivel + 1, p - izqdato.size(), 'L'); 
		p = max(p, (int)output[nivel + 1].size()); 
	}

	int space = p - output[nivel].size(); 
	if(space > 0)
		output[nivel] += string(space, ' '); 
	int habitacion = nodo->valor.getHabitacion(); 
	string nododato = SP + to_string(habitacion) + SP; 
	output[nivel] += nododato; 

	space = p + SP.size() - linkAbove[nivel].size(); 
	if(space > 0)
		linkAbove[nivel] += string(space, ' '); 
	linkAbove[nivel] += linkChar; 

	if(nodo->der)
		dibujarNodo(output, linkAbove, nodo->der, nivel + 1, output[nivel].size(), 'R'); 
}

void Arbol::inorden(pnodoAbb nodo)
{
	if(nodo == NULL)
		return; 
	inorden(nodo->izq); 
	nodo->valor.saludarPacienteCola(); 
	inorden(nodo->der); 
}

void Arbol::mostrarApendicitis()
{
	//sin recorrer la raiz ficticia: inorden directo del subarbol izquierdo (habitaciones 101-199) 
	if(raiz == NULL || raiz->izq == NULL)
	{
		cout<<"\tNo hay pacientes de apendicitis en el arbol\n"; 
		return; 
	}
	inorden(raiz->izq); 
}

void Arbol::mostrarHernias()
{
	//sin recorrer la raiz ficticia: inorden directo del subarbol derecho (habitaciones 201-299) 
	if(raiz == NULL || raiz->der == NULL)
	{
		cout<<"\tNo hay pacientes de hernias en el arbol\n"; 
		return; 
	}
	inorden(raiz->der); 
}

void Arbol::mostrarInorden()
{
	//opcion P: recorremos el arbol en inorden sin incluir al paciente ficticio de la raiz 
	if(vacio())
	{
		cout<<"\tEl arbol esta vacio\n"; 
		return; 
	}
	inorden(raiz->izq); 
	inorden(raiz->der); 
}

pnodoAbb Arbol::minimo(pnodoAbb nodo)
{
	//el menor esta siempre en la rama izquierda: bajamos sin recorrer nada mas 
	if(nodo == NULL)
		return NULL; 
	while(nodo->izq != NULL)
		nodo = nodo->izq; 
	return nodo; 
}

pnodoAbb Arbol::maximo(pnodoAbb nodo)
{
	//el mayor esta siempre en la rama derecha: bajamos sin recorrer nada mas 
	if(nodo == NULL)
		return NULL; 
	while(nodo->der != NULL)
		nodo = nodo->der; 
	return nodo; 
}

Paciente Arbol::encontrarHabitacion(bool apendicitis, bool buscarMayor)
{
	//opcion Q: elegimos el subarbol segun la enfermedad y bajamos al extremo que toque 
	if(raiz == NULL)
		return Paciente::pacienteVacio(); 
	pnodoAbb subarbol; 
	if(apendicitis)
		subarbol = raiz->izq; 
	else
		subarbol = raiz->der; 
	if(subarbol == NULL)
		return Paciente::pacienteVacio(); 
	if(buscarMayor)
		return maximo(subarbol)->valor; 
	return minimo(subarbol)->valor; 
}

int Arbol::contarImpares(pnodoAbb nodo)
{
	//opcion R: contamos los pacientes con numero de habitacion impar 
	if(nodo == NULL)
		return 0; 
	int contador = contarImpares(nodo->izq) + contarImpares(nodo->der); 
	if(nodo->valor.getHabitacion() % 2 != 0)
		contador++; 
	return contador; 
}

int Arbol::contarImpares()
{
	return contarImpares(raiz); 
}

void Arbol::mostrarHojas(pnodoAbb nodo)
{
	//opcion T: un nodo hoja es el que no tiene ninguno de los dos hijos 
	if(nodo == NULL)
		return; 
	if(nodo->izq == NULL && nodo->der == NULL)
	{
		nodo->valor.saludarPacienteCola(); 
		return; 
	}
	mostrarHojas(nodo->izq); 
	mostrarHojas(nodo->der); 
}

void Arbol::mostrarHojas()
{
	//opcion T: cabecera + recorrido en preorden de los nodos hoja 
	if(vacio())
	{
		cout<<"\tNo hay pacientes almacenados en nodos hoja\n"; 
		return; 
	}
	cout<<"Pacientes almacenados en nodos hoja:\n"; 
	mostrarHojas(raiz); 
}

bool Arbol::existe(pnodoAbb nodo, int habitacion)
{
	//busqueda propia del ABB: bajamos por la rama que toca, sin recorrer todo el arbol 
	while(nodo != NULL)
	{
		if(habitacion < nodo->valor.getHabitacion())
			nodo = nodo->izq; 
		else if(habitacion > nodo->valor.getHabitacion())
			nodo = nodo->der; 
		else
			return true; 
	}
	return false; 
}

pnodoAbb Arbol::borrarNodo(pnodoAbb nodo)
{
	//borra un nodo segun los 3 casos del guion de teoria (Sesion 9) 
	pnodoAbb nuevo; 
	if(nodo->izq == NULL)
	{
		//caso sin hijo izquierdo (hoja o solo hijo derecho): cuelga el derecho 
		nuevo = nodo->der; 
		delete nodo; 
	}
	else if(nodo->der == NULL)
	{
		//caso solo hijo izquierdo: cuelga el izquierdo 
		nuevo = nodo->izq; 
		delete nodo; 
	}
	else
	{
		//caso dos hijos: copiamos el maximo del subarbol izquierdo y borramos ese 
		Paciente e = maximo(nodo->izq)->valor; 
		nodo->valor = e; 
		nodo->izq = eliminar(nodo->izq, e.getHabitacion()); 
		nuevo = nodo; 
	}
	return nuevo; 
}

pnodoAbb Arbol::eliminar(pnodoAbb nodo, int habitacion)
{
	//borrado recursivo: reengancha el subarbol que devuelva borrarNodo 
	if(nodo == NULL)
		return NULL; 
	if(habitacion < nodo->valor.getHabitacion())
		nodo->izq = eliminar(nodo->izq, habitacion); 
	else if(habitacion > nodo->valor.getHabitacion())
		nodo->der = eliminar(nodo->der, habitacion); 
	else
	{
		nodo = borrarNodo(nodo); 
	}
	return nodo; 
}

bool Arbol::eliminar(int habitacion)
{
	if(raiz == NULL)
	{
		cout<<"\tEl arbol esta vacio\n"; 
		return false; 
	}
	if(habitacion == 200)
	{
		cout<<"\tLa habitacion 200 es el paciente ficticio de la raiz, no se puede eliminar\n"; 
		return false; 
	}
	if(!existe(raiz, habitacion))
	{
		cout<<"\tNo hay ningun paciente en la habitacion "<<habitacion<<"\n"; 
		return false; 
	}
	raiz = eliminar(raiz, habitacion); 
	longitud--; //se elimina un paciente del arbol 
	return true; 
}

void Arbol::anular(pnodoAbb nodo)
{
	//liberacion en postorden: primero los hijos, luego el nodo (guion de teoria, Ejercicio 5) 
	if(nodo != NULL)
	{
		anular(nodo->izq); 
		anular(nodo->der); 
		delete nodo; 
	}
}

void Arbol::borrar()
{
	anular(raiz); 
	raiz = NULL; 
	longitud = 0; 
}

int Arbol::getLongitud()
{
	// devuelve el numero de pacientes que hay en el arbol
	return this-> longitud; 
}

bool Arbol::vacio()
{
	return raiz == NULL || (raiz->izq == NULL && raiz->der == NULL); 
}

Arbol::~Arbol()
{
	this->borrar(); 
}
