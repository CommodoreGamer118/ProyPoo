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