#ifndef NODOARBOL_HPP
#define NODOARBOL_HPP

#include "Paciente.hpp"

using namespace std; 

class NodoArbol
{
	public: 
		NodoArbol(Paciente p); 
		NodoArbol(); //definido en NodoArbol.cpp: nodo vacio con paciente sentinela
		~NodoArbol(); 
	private: 
		Paciente valor; 
		NodoArbol* izq; 
		NodoArbol* der; 
		
		friend class Arbol; 
}; 
typedef NodoArbol* pnodoAbb; 

#endif // NODOARBOL_HPP
