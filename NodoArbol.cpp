#include "NodoArbol.hpp"

NodoArbol::NodoArbol(Paciente p)
{
	valor = p; 
	izq = NULL; 
	der = NULL; 
}
NodoArbol::NodoArbol()
{
	// nodo vacio: su valor es el paciente sentinela (identificador -1)
	valor = Paciente::pacienteVacio(); 
	izq = NULL; 
	der = NULL; 
}
NodoArbol::~NodoArbol()
{
}
