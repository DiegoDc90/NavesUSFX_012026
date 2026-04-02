#pragma once

// ==========================================
// CLASE NODO: El "vagón" que guarda el dato
// ==========================================
template <typename T>
class Nodo
{
public:
	T dato;             // El bloque o dato que guardamos
	Nodo<T>* siguiente; // Puntero al siguiente vagón

	Nodo(T _dato)
	{
		dato = _dato;
		siguiente = nullptr;
	}
};

// ==========================================
// CLASE LISTA: El contenedor principal
// ==========================================
template <typename T>
class Lista
{
private:
	Nodo<T>* cabeza; // Puntero al primer elemento de la lista
	int cantidad;    // Para saber cuántos bloques tenemos

public:
	Lista();
	~Lista();
	void insertarFinal(T dato);
	void eliminarInicio();
	bool estaVacia();
	int getTamano();
	Nodo<T>* getCabeza();
};

// ==========================================
// IMPLEMENTACIÓN DE LOS MÉTODOS INLINE
// ==========================================

template<typename T>
inline Lista<T>::Lista()
{
	cabeza = nullptr; // Al inicio, la lista está vacía
	cantidad = 0;
}

template<typename T>
inline Lista<T>::~Lista()
{
	// Destructor vital en C++: Limpiamos la memoria dinámica para no dejar basura
	while (!estaVacia())
	{
		eliminarInicio();
	}
}

template<typename T>
inline void Lista<T>::insertarFinal(T dato)
{
	// 1. Creamos el nuevo nodo dinámicamente
	Nodo<T>* nuevoNodo = new Nodo<T>(dato);

	// 2. Si la lista está vacía, el nuevo nodo es la cabeza
	if (estaVacia())
	{
		cabeza = nuevoNodo;
	}
	else
	{
		// 3. Si no, recorremos la lista usando un puntero auxiliar hasta el final
		Nodo<T>* actual = cabeza;
		while (actual->siguiente != nullptr)
		{
			actual = actual->siguiente;
		}
		// Conectamos el último nodo con el nuevo
		actual->siguiente = nuevoNodo;
	}
	cantidad++;
}

template<typename T>
inline void Lista<T>::eliminarInicio()
{
	if (!estaVacia())
	{
		Nodo<T>* aux = cabeza;
		cabeza = cabeza->siguiente; // Movemos la cabeza al siguiente
		delete aux;                 // Liberamos la memoria del viejo inicio
		cantidad--;
	}
}

template<typename T>
inline bool Lista<T>::estaVacia()
{
	return cabeza == nullptr;
}

template<typename T>
inline int Lista<T>::getTamano()
{
	return cantidad;
}

template<typename T>
inline Nodo<T>* Lista<T>::getCabeza()
{
	return cabeza;
}