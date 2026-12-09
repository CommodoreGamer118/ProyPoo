#include <string>
#include <fstream>
#include <iostream>
#include <cctype>

using namespace std;

class CNodo;
class CLista;
class CPila;
class CCola;
class CContacto;
class CLlamada;
class archivo;
class Utility;

class CNodo
{
	public:
		void* idato;
		CNodo* pant, * psig;
		void insertarAdelante(void* id);
		void* borrarAdelante();
};

class CLista
{
	public:
		CNodo inicio, fin;
		CLista();
		void* eliminaInicio();
		void* eliminaFin();
		void insertarInicio(void* n);
		void insertarFinal(void* n);
		void imprimir();
		int size();
		bool isEmpty();
		void vaciar();
};

class CPila
{
	public:
		CLista Lista;
		CPila();
		void Push(void* d);
		void* Pop();
		bool IsEmpty();
		void Imprime();
};

class CCola
{
	public:
		CLista Lista;
		CCola();
		void Push(void* d);
		void* Pop();
		bool IsEmpty();
		void Imprime();
};

class CContacto
{
	private:
		string numero;
		string email;
		string direccion;

	public:
		string nombre;
		int numLlamadas;
		CContacto();
		void capturar();
		void mostrar();
		void modificar(int);
		CContacto* buscar(CLista* List, string, int);
		void eliminar(CLista* List);
		void contarllamada();

	friend class archivo;
	friend class CLlamada;
};

class CLlamada
{
	public:
		string numero;
		string tipo;
		string fecha;
		string hora;
		int duracion;
		CContacto* contacto;
		CLlamada();
		void capturar(string);
		void mostrar();
};

class archivo
{
	private:
		ofstream escribir;
		ifstream leer;
	public:
		void guardarContactos(CLista& lista);
		void leerContactos(CLista& lista);
		void guardarLlamadas(CLista& lista);
		void leerLlamadas(CLista& lista);
};

class Utility
{
	public:
		static string aMinusculas(string s);
		static void shellSortLlamadas(CLlamada* arr[], int n);
		static void shellSortContactos(CContacto* arr[], int n);
};

string Utility::aMinusculas(string s)
{
	for (int i = 0; i < s.length(); i++)
		s[i] = tolower(s[i]);
	return s;
}

void Utility::shellSortLlamadas(CLlamada* arr[], int n)
{
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < n; i++)
		{
			CLlamada* temp = arr[i];
			int j;
			for (j = i; j >= gap && arr[j - gap]->duracion < temp->duracion; j -= gap)
				arr[j] = arr[j - gap];
			arr[j] = temp;
		}
	}
}

void Utility::shellSortContactos(CContacto* arr[], int n)
{
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < n; i++)
		{
			CContacto* temp = arr[i];
			int j;
			for (j = i; j >= gap && arr[j - gap]->numLlamadas < temp->numLlamadas; j -= gap)
				arr[j] = arr[j - gap];
			arr[j] = temp;
		}
	}
}

void CNodo::insertarAdelante(void* id)
{
	CNodo* nuevo = new CNodo;
	nuevo->idato = id;
	nuevo->psig = this->psig;
	nuevo->pant = this;
	this->psig->pant = nuevo;
	this->psig = nuevo;
}

void* CNodo::borrarAdelante()
{
	if (this->psig == nullptr) return nullptr;
	CNodo* death = this->psig;
	void* dato = death->idato;
	this->psig = death->psig;
	if (this->psig != nullptr)
		this->psig->pant = this;
	delete death;
	return dato;
}

CLista::CLista()
{
	inicio.psig = &fin;
	fin.pant = &inicio;
}

void* CLista::eliminaInicio()
{
	return inicio.borrarAdelante();
}

void* CLista::eliminaFin()
{
	if (isEmpty()) return nullptr;
	return fin.pant->pant->borrarAdelante();
}

void CLista::insertarInicio(void* n)
{
	inicio.insertarAdelante(n);
}

void CLista::insertarFinal(void* n)
{
	fin.pant->insertarAdelante(n);
}

void CLista::imprimir()
{
	CNodo* act = inicio.psig;
	while (act != &fin)
	{
		cout << act->idato << "->";
		act = act->psig;
	}
	cout << endl;
}

int CLista::size()
{
	int c = 0;
	CNodo* act = inicio.psig;
	while (act != &fin)
	{
		c++;
		act = act->psig;
	}
	return c;
}

bool CLista::isEmpty()
{
	return inicio.psig == &fin;
}

void CLista::vaciar()
{
	while (!isEmpty())
		eliminaInicio();
}

CPila::CPila() {}

void CPila::Push(void* d)
{
	Lista.insertarInicio(d);
}

void* CPila::Pop()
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

CCola::CCola() {}

void CCola::Push(void* d)
{
	Lista.insertarFinal(d);
}

void* CCola::Pop()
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

CContacto::CContacto()
{
	nombre = "";
	numero = "";
	email = "";
	direccion = "";
	numLlamadas = 0;
}

void CContacto::capturar()
{
	cout << "Nombre: ";
	getline(cin, nombre);
	cout << "Numero: ";
	getline(cin, numero);
	cout << "Email: ";
	getline(cin, email);
	cout << "Direccion: ";
	getline(cin, direccion);
}

void CContacto::mostrar()
{
	cout << "Nombre: " << nombre << endl;
	cout << "Numero: " << numero << endl;
	cout << "Email: " << email << endl;
	cout << "Direccion: " << direccion << endl;
	cout << "Llamadas: " << numLlamadas << endl;
}

void CContacto::modificar(int att)
{
	string dt = "";
	cout << "Ingrese el nuevo valor:" << endl;
	getline(cin, dt);
	cout << endl;

	cout << "Seguro? s/n: ";
	char s;
	cin >> s;
	cin.ignore();

	if (char(tolower(s)) != 's')
	{
		cout << "No se modifico" << endl;
		return;
	}

	switch (att)
	{
		case 1:
			this->nombre = dt;
			break;

		case 2:
			this->numero = dt;
			break;

		case 3:
			this->email = dt;
			break;
		case 4:
			this->direccion = dt;
			break;
	}
}

CContacto* CContacto::buscar(CLista *List, string data, int typ)
{
	CNodo* act = List->inicio.psig;

	switch (typ)
	{
		case 1:		//buscar por nombre
		{
			while (act != &List->fin)
			{
				CContacto* c = (CContacto*)act->idato;
				if (Utility::aMinusculas(c->nombre) == Utility::aMinusculas(data))
				{
					return c;
				}
				act = act->psig;
			}
			break;
		}

		case 2:		//buscar por numero
		{
			while (act != &List->fin)
			{
				CContacto* c = (CContacto*)act->idato;
				if (c->numero == data)
				{
					return c;
				}
				act = act->psig;
			}
			break;
		}
	}
	return nullptr;
}

void CContacto::eliminar(CLista* List)
{
	CNodo* act = List->inicio.psig;
	while (act != &List->fin)
	{
		CContacto* c = (CContacto*)act->idato;
		if (c == this)
		{
			act->pant->borrarAdelante();
			return;
		}
		act = act->psig;
	}
}

void CContacto::contarllamada()
{
	this->numLlamadas++;
}

CLlamada::CLlamada()
{
	numero = "";
	tipo = "";
	fecha = "";
	hora = "";
	duracion = 0;
	contacto = nullptr;
}

void CLlamada::capturar(string t)
{
	tipo = t;
	cout << "Numero: ";
	getline(cin, numero);
	cout << "Fecha: ";
	getline(cin, fecha);
	cout << "Hora: ";
	getline(cin, hora);
	cout << "Duracion (seg): ";
	cin >> duracion;
	cin.ignore();
}

void CLlamada::mostrar()
{
	cout << tipo << " " << numero << " " << fecha << " " << hora << " " << duracion << "s";
	if (contacto != nullptr)
	{
		cout << " (" << contacto->nombre << ")";
	}
	cout << endl;
}

void archivo::guardarContactos(CLista& lista)
{
	escribir.open("contactos.txt");
	CNodo* act = lista.inicio.psig;
	while (act != &lista.fin)
	{
		CContacto* c = (CContacto*)act->idato;
		escribir << c->nombre << "|" << c->numero << "|" << c->email << "|" << c->direccion << "|" << c->numLlamadas << endl;
		act = act->psig;
	}
	escribir.close();
	cout << "Contactos guardados" << endl;
}

void archivo::leerContactos(CLista& lista)
{
	leer.open("contactos.txt");
	if (!leer)
	{
		cout << "No hay archivo de contactos" << endl;
		return;
	}
	lista.vaciar();
	string linea;
	while (getline(leer, linea))
	{
		CContacto* c = new CContacto;
		size_t p1 = linea.find('|');
		size_t p2 = linea.find('|', p1 + 1);
		size_t p3 = linea.find('|', p2 + 1);
		size_t p4 = linea.find('|', p3 + 1);
		c->nombre = linea.substr(0, p1);
		c->numero = linea.substr(p1 + 1, p2 - p1 - 1);
		c->email = linea.substr(p2 + 1, p3 - p2 - 1);
		c->direccion = linea.substr(p3 + 1, p4 - p3 - 1);
		c->numLlamadas = stoi(linea.substr(p4 + 1));
		lista.insertarFinal(c);
	}
	leer.close();
	cout << "Contactos cargados" << endl;
}

void archivo::guardarLlamadas(CLista& lista)
{
	escribir.open("llamadas.txt");
	CNodo* act = lista.inicio.psig;
	while (act != &lista.fin)
	{
		CLlamada* l = (CLlamada*)act->idato;
		escribir << l->tipo << "|" << l->numero << "|" << l->fecha << "|" << l->hora << "|" << l->duracion << endl;
		act = act->psig;
	}
	escribir.close();
	cout << "Llamadas guardadas" << endl;
}

void archivo::leerLlamadas(CLista& lista)
{
	leer.open("llamadas.txt");
	if (!leer)
	{
		cout << "No hay archivo de llamadas" << endl;
		return;
	}
	lista.vaciar();
	string linea;
	while (getline(leer, linea))
	{
		CLlamada* l = new CLlamada;
		size_t p1 = linea.find('|');
		size_t p2 = linea.find('|', p1 + 1);
		size_t p3 = linea.find('|', p2 + 1);
		size_t p4 = linea.find('|', p3 + 1);
		l->tipo = linea.substr(0, p1);
		l->numero = linea.substr(p1 + 1, p2 - p1 - 1);
		l->fecha = linea.substr(p2 + 1, p3 - p2 - 1);
		l->hora = linea.substr(p3 + 1, p4 - p3 - 1);
		l->duracion = stoi(linea.substr(p4 + 1));
		lista.insertarFinal(l);
	}
	leer.close();
	cout << "Llamadas cargadas" << endl;
}

int main()
{

	CCola colaContactos;
	CPila pilaLlamadas;

	archivo arch;
	arch.leerContactos(colaContactos.Lista);
	arch.leerLlamadas(pilaLlamadas.Lista);
	bool activo = true;

	while (activo)
	{
		cout << endl;
		cout << "Agenda telefonica" << endl;
		cout << "c) Contactos" << endl;
		cout << "l) Llamadas" << endl;
		cout << "a) Archivos" << endl;
		cout << "s) Salir" << endl;

		char opt0;
		cin >> opt0;
		cin.ignore();
		cout << endl;

		switch (char(tolower(opt0)))
		{
			case 'c':
			{
				cout << "1: Agregar" << endl;
				cout << "2: Buscar" << endl;
				cout << "3: Eliminar" << endl;
				cout << "4: Modificar" << endl;
				cout << "5: Mostrar todos" << endl;
				cout << "s: Volver" << endl;

				char opt1;
				cin >> opt1;
				cin.ignore();
				cout << endl;

				switch (char(tolower(opt1)))
				{
					case '1':
					{
						CContacto * temp = new CContacto;
						temp->capturar();
						CContacto* existe = nullptr;

						existe = temp->buscar(&colaContactos.Lista, temp->nombre, 1);

						if (existe != nullptr)
						{
							cout << "Este contacto ya existe. Porfavor escriba un nombre distinto." << endl;

							string TN = temp->nombre;
							while (TN == temp->nombre)
							{
								cout << "Ingrese un nombre diferente:" << endl;
								getline(cin, TN);
								cout << endl;
								if (TN != temp->nombre)
								{
									temp->nombre = TN;
									colaContactos.Push(temp);
									break;
								}
							}
						}
						else
						{
							colaContactos.Push(temp);
						}
						break;
					}

					case '2':
					{
						cout << "Buscar por?" << endl;
						cout << "1: Nombre" << endl;
						cout << "2: Numero: " << endl;

						int opt3;
						cin >> opt3;
						cin.ignore();
						cout << endl;

						switch (opt3)
						{
							case 1:
							{
								string nom;
								cout << "Nombre: ";
								getline(cin, nom);
								cout << endl;

								CContacto temp;
								CContacto *found = nullptr;

								found = temp.buscar(&colaContactos.Lista, nom, 1);
								if (found != nullptr)
								{
									found->mostrar();
								}
								else
								{
									cout << "No encontrado" << endl;
								}

								break;
							}

							case 2:
							{
								string num;
								cout << "Numero: ";
								getline(cin, num);
								cout << endl;

								CContacto temp;
								CContacto *found = nullptr;

								found = temp.buscar(&colaContactos.Lista, num, 2);

								if (found != nullptr)
								{
									found->mostrar();
								}
								else
								{
									cout << "No encontrado" << endl;
								}

								break;
							}
						}
						break;
					}

					case '3':
					{
						cout << "Nombre a borrar: ";
						string nom;
						getline(cin, nom);
						cout << endl;

						CContacto temp;
						CContacto* found = nullptr;
						found = temp.buscar(&colaContactos.Lista, nom, 1);

						if (found != nullptr)
						{
							found->mostrar();
							cout << "Seguro? s/n: ";

							char s;
							cin >> s;
							cin.ignore();

							if (char(tolower(s)) == 's')
							{
								found->eliminar(&colaContactos.Lista);
								delete found;
								cout << "Borrado" << endl;
							}
						}
						else
						{
							cout << "No encontrado" << endl;
						}

						break;
					}

					case '4':
					{
						string nom;
						cout << "Nombre a modificar: ";
						getline(cin, nom);
						cout << endl;

						CContacto temp;
						CContacto* found = nullptr;

						found = temp.buscar(&colaContactos.Lista, nom, 1);

						if (found != nullptr)
						{
							found->mostrar();
							cout << endl;
							cout << "Modificar?:" << endl;
							cout << "1: Nombre" << endl;
							cout << "2: Numero" << endl;
							cout << "3: Email" << endl;
							cout << "4: Direccion" << endl;

							int opt4;
							cin >> opt4;
							cin.ignore();

							found->modificar(opt4);
						}
						else
						{
							cout << "No encontrado" << endl;
						}
						break;
					}

					case '5':
					{
						CNodo * act = colaContactos.Lista.inicio.psig;

						int total = 0;
						while (act != &colaContactos.Lista.fin)
						{
							CContacto* c = (CContacto*)act->idato;
							c->mostrar();
							total++;
							act = act->psig;
						}
						cout << "Total de contactos: " << total << endl;
						break;
					}
					break;
				}
				break;
			}

			case 'l':
			{
				cout << "Menu de llamadas:" << endl;
				cout << "1: Capturar saliente" << endl;
				cout << "2: Capturar entrante" << endl;
				cout << "3: Listados" << endl;
				cout << "s: Volver" << endl;

				char ol;
				cin >> ol;
				cin.ignore();

				switch (ol)
				{
					case '1':
					{
						CLlamada* l = new CLlamada;
						l->capturar("SAL");

						CContacto temp;
						CContacto* c = temp.buscar(&colaContactos.Lista, l->numero, 2);

						if (c != nullptr)
						{
							l->contacto = c;
							c->contarllamada();
						}

						pilaLlamadas.Push(l);
						break;
					}

					case '2':
					{
						CLlamada* l = new CLlamada;
						l->capturar("ENT");

						CContacto temp;
						CContacto* c = temp.buscar(&colaContactos.Lista, l->numero, 2);

						if (c != nullptr)
						{
							l->contacto = c;
							c->contarllamada();
						}

						pilaLlamadas.Push(l);
						break;
					}

					case '3':
					{
						cout << "1: Llamadas ordenadas por duracion (mayor a menor)" << endl;
						cout << "2: Contactos ordenados por cantidad de llamadas" << endl;
						cout << "3: Todas las llamadas (sin orden)" << endl;

						int opt4;
						cin >> opt4;
						cin.ignore();

						switch (opt4)
						{
							case 1:
							{
								int n = pilaLlamadas.Lista.size();
								if (n == 0)
								{
									cout << "No hay llamadas" << endl;
									break;
								}

								CLlamada** arr = new CLlamada * [n];
								CNodo* act = pilaLlamadas.Lista.inicio.psig;
								int i = 0;
								while (act != &pilaLlamadas.Lista.fin)
								{
									arr[i++] = (CLlamada*)act->idato;
									act = act->psig;
								}

								Utility::shellSortLlamadas(arr, n);

								for (int k = 0; k < n; k++)
									arr[k]->mostrar();

								delete[] arr;
								break;
							}

							case 2:
							{
								int n = colaContactos.Lista.size();
								if (n == 0)
								{
									cout << "No hay contactos" << endl;
									break;
								}

								CContacto** arr = new CContacto * [n];
								CNodo* act = colaContactos.Lista.inicio.psig;
								int i = 0;
								while (act != &colaContactos.Lista.fin)
								{
									arr[i++] = (CContacto*)act->idato;
									act = act->psig;
								}

								Utility::shellSortContactos(arr, n);

								for (int k = 0; k < n; k++)
									arr[k]->mostrar();

								delete[] arr;
								break;
							}

							case 3:
							{
								CNodo* act = pilaLlamadas.Lista.inicio.psig;
								while (act != &pilaLlamadas.Lista.fin)
								{
									CLlamada* l = (CLlamada*)act->idato;
									l->mostrar();
									act = act->psig;
								}
								break;
							}
						}
						break;
					}
				}
				break;
			}

			case 'a':
			{
				cout << "1: Guardar contactos" << endl;
				cout << "2: Cargar contactos" << endl;
				cout << "3: Guardar llamadas" << endl;
				cout << "4: Cargar llamadas" << endl;
				cout << "s: Volver" << endl;

				char oa;
				cin >> oa;
				cin.ignore();

				switch (oa)
				{
					case '1':
						arch.guardarContactos(colaContactos.Lista);
						break;

					case '2':
						arch.leerContactos(colaContactos.Lista);
						break;

					case '3':
						arch.guardarLlamadas(pilaLlamadas.Lista);
						break;

					case '4':
						arch.leerLlamadas(pilaLlamadas.Lista);
						break;
				}

				break;
			}

			case 's':
			{
				activo = false;
				break;
			}
		}
	}

	arch.guardarContactos(colaContactos.Lista);
	arch.guardarLlamadas(pilaLlamadas.Lista);

	return 0;
}