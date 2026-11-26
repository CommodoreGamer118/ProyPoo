#include <string>
#include <fstream>
#include <iostream>

using namespace std;

class CContacto
{
	private:
		string nombre;
		string numero;
		string email;
		string direccion;

	public:
		CContacto();
		void Buscar();
		void Mostrar();
		void Eliminar();
		void Modificar();
		void MostrarTodos();

		friend class CLlamada;
};

class CLlamada
{
	private:


	public:



};

class CNodo
{
	public:
		int idato;
		CNodo* pant, * psig;
		void insertarAdelante(int);
		int borrarAdelante();
};

class CLista
{
	public:
		CNodo inicio, fin;
		CLista();
		int eliminaInicio(); // elimina el primer nodo de la lista NO el inicio
		int eliminaFin(); //elimina el ultimo nodo de la lista NO el fin
		void insertarInicio(int n);
		void insertarFinal(int n);
		void imprimir();
		int size(); //cuenta cuantos nodos tiene la lista no incluye inicio ni fin
		bool isEmpty(); //regresa un verdadero si la lista esta vacía
		void vaciar();
};

class CPila
{
public:
	CPila();
	CLista Lista;
	void Push(int iData);
	int Pop();
	bool IsEmpty();
	void Imprime();
	int Tos();
};

class CCola
{
public:
	CCola();
	CLista Lista;
	void Push(int iData);
	int Pop();
	bool IsEmpty();
	void Imprime();
};

void CNodo::insertarAdelante(int id)
{
	CNodo* newNodo = new CNodo;
	newNodo->idato = id;
	newNodo->psig = this->psig;
	newNodo->pant = this;
	this->psig->pant = newNodo;
	this->psig = newNodo;
}

int CNodo::borrarAdelante()
{
	if (this->psig == nullptr) return 0;
	CNodo* death = this->psig;
	int lib = death->idato;
	this->psig = death->psig;

	if (this->psig != nullptr)
	{
		this->psig->pant = this;
	}

	delete death;
	return lib;
}

CLista::CLista()
{
	inicio.psig = &fin;
	fin.pant = &inicio;
}

int CLista::eliminaInicio()
{
	int r;
	r = inicio.borrarAdelante();
	return r;
}

int CLista::eliminaFin()
{
	if (isEmpty()) return 0;

	CNodo* ult = fin.pant->pant;
	return ult->borrarAdelante();
}

void CLista::insertarInicio(int i)
{
	inicio.insertarAdelante(i);
}

void CLista::insertarFinal(int i)
{
	fin.pant->insertarAdelante(i);
}

void CLista::imprimir()
{
	cout << endl;
	cout << "La lista contiene los siguientes elementos:" << endl;

	CNodo* actual = inicio.psig;
	while (actual != &fin && actual != nullptr)
	{
		cout << actual->idato << "->";
		actual = actual->psig;
	}
	cout << endl;
}

int CLista::size()
{
	int count = 0;

	CNodo* act = inicio.psig;

	while (act != &fin)
	{
		count++;
		act = act->psig;
	}

	return count;
}

bool CLista::isEmpty()
{
	if (inicio.psig == &fin)
	{
		return true;
	}

	return false;
}

void CLista::vaciar()
{
	while (!isEmpty())
	{
		eliminaInicio();
	}
}

CPila::CPila() {}

void CPila::Push(int iData)
{
	Lista.insertarInicio(iData);
}

int CPila::Pop()
{
	return Lista.eliminaInicio();
}

bool CPila::IsEmpty()
{
	return Lista.isEmpty();
}

void CPila::Imprime()
{
	Lista.imprimir();
}

int CPila::Tos()
{
	return Lista.inicio.psig->idato;
}

CCola::CCola() {}

void CCola::Push(int iData)
{
	Lista.insertarFinal(iData);
}

int CCola::Pop()
{
	return Lista.eliminaInicio();
}

bool CCola::IsEmpty()
{
	return Lista.isEmpty();
}

void CCola::Imprime()
{
	Lista.imprimir();
}


int main()
{
	bool active = true;

	while (active)
	{
		char opt;
		cin >> opt;

		switch (opt)
		{
			case 'C':
				
				break;

			case 'L':

				break;

			case 'A':

				break;

			case 'S':

				break;
		}
	}




	return 0;
}