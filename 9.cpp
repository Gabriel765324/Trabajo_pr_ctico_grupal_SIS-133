#include "bits/stdc++.h"
using namespace std;
const int Espacio_para_datos = 9;
struct Llave{
    int _ndice, Generaci_n;
    Llave(){}
    Llave(int i, int g){
        _ndice = i;
        Generaci_n = g;
    }
    void Mostrar(){
        cout<<"Índice: "<<_ndice<<".\nGeneración: "<<Generaci_n<<".\n";
    }
};
template<typename T>
struct Mapa{
    int n;
    vector<T> Valores;
    vector<int> Generaciones, Siguiente;
    vector<bool> En_uso;
    T Nada;
    bool _xito;
    Mapa(){
        n = 0;
        _xito = false;
    }
    void Inicializar(){
        n = 0;
        _xito = false;
        cout<<"¿Cuántas posiciones quiere reservar inicialmente para el mapa?\n";
        int r;
        cin>>r;
        if(r > 0){
            Valores.reserve(r);
            Generaciones.reserve(r);
            Siguiente.reserve(r);
            En_uso.reserve(r);
        }
    }
    Llave Insertar(T Valor){
        if(Siguiente.empty()){
            int Doble = (n == 0) ? 1 : (n<<1);
            for(; n < Doble; n++){
                Valores.push_back(Nada);
                Generaciones.push_back(0);
                Siguiente.push_back(n);
                En_uso.push_back(false);
            }
        }
        int Libre = Siguiente.back();
        Siguiente.pop_back();
        Valores[Libre] = Valor;
        Generaciones[Libre]++;
        En_uso[Libre] = true;
        Llave Retorno = Llave(Libre, Generaciones[Libre]);
        return Retorno;
    }
    T* Conseguir(Llave Buscar){
        _xito = false;
        if(Buscar._ndice < 0 or Buscar._ndice >= n or Buscar.Generaci_n <= 0 or Generaciones[Buscar._ndice] != Buscar.Generaci_n or !En_uso[Buscar._ndice]){
            cout<<"La llave no es válida.\n";
            return &Nada;
        }
        _xito = true;
        return &Valores[Buscar._ndice];
    }
    bool Eliminar(Llave Borrable){
        if(Borrable._ndice < 0 or Borrable._ndice >= n or Borrable.Generaci_n <= 0 or Generaciones[Borrable._ndice] != Borrable.Generaci_n or !En_uso[Borrable._ndice]){
            cout<<"La llave no es válida.\n";
            return false;
        }
        En_uso[Borrable._ndice] = false;
        Siguiente.push_back(Borrable._ndice);
        cout<<"Se borró el elemento.\n";
        return true;
    }
    void Destruir(){
        n = 0;
        vector<T> Borrante0;
        swap(Valores, Borrante0);
        vector<bool> Borrante1;
        swap(En_uso, Borrante1);
        vector<int> Borrante2, Borrante3;
        swap(Generaciones, Borrante2);
        swap(Siguiente, Borrante3);
        cout<<"Se destruyó el mapa.\n";
    }
    void Mostrar(){
        cout<<"Valores:      ";
        for(int i = 0; i < n; i++){
            if(En_uso[i]) cout<<"\033[32m"<<setw(Espacio_para_datos)<<Valores[i]<<"\033[0m"<<" ";
            else cout<<"\033[31m"<<setw(Espacio_para_datos)<<"No usado."<<"\033[0m"<<" ";
        }
        cout<<"\nÍndices:      ";
        for(int i = 0; i < n; i++){
            if(En_uso[i]) cout<<"\033[32m"<<setw(Espacio_para_datos)<<i<<"\033[0m"<<" ";
            else cout<<"\033[31m"<<setw(Espacio_para_datos)<<"No usado."<<"\033[0m"<<" ";
        }
        cout<<"\nGeneraciones: ";
        for(int i = 0; i < n; i++){
            if(En_uso[i]) cout<<"\033[32m"<<setw(Espacio_para_datos)<<Generaciones[i]<<"\033[0m"<<" ";
            else cout<<"\033[31m"<<setw(Espacio_para_datos)<<"No usado."<<"\033[0m"<<" ";
        }
        cout<<"\n";
        /*
        cout<<"Siguientes:   ";
        for(int i = 0; i < n; i++){
            if(En_uso[i] or true) cout<<"\033[32m"<<setw(Espacio_para_datos)<<Siguiente[i]<<"\033[0m"<<" ";
            else cout<<"\033[31m"<<setw(Espacio_para_datos)<<"No usado."<<"\033[0m"<<" ";
        }
        cout<<"\n";
        */
    }
};
int main(){
    cout<<"\033[2J\033[H";
    Mapa<int> Unordered_map_2 = Mapa<int>();
    Unordered_map_2.Inicializar();
    while(1){
        cout<<"\033[2J\033[H";
        cout<<"Bienvenido al mapa de ranuras, el estado actual es:\n";
        Unordered_map_2.Mostrar();
        cout<<"0. Insertar.\n";
        cout<<"1. Conseguir.\n";
        cout<<"2. Eliminar.\n";
        cout<<"3. Destruir.\n";
        cout<<"4. Final.\n";
        int o, v, i, g;
        bool Eliminado;
        int* Actual;
        Llave Obtenida;
        cin>>o;
        switch(o){
            case 0:
            cout<<"Dé el valor a insertar.\n";
            cin>>v;
            Obtenida = Unordered_map_2.Insertar(v);
            cout<<"La llave es "<<Obtenida._ndice<<" "<<Obtenida.Generaci_n<<".\n";
            break;
            case 1:
            cout<<"Dé el índice y la generación (los valores de la llave).\n";
            cin>>i>>g;
            Actual = Unordered_map_2.Conseguir(Llave(i, g));
            if(Unordered_map_2._xito){
                cout<<"El valor es "<<*Actual<<".\n";
                Unordered_map_2._xito = false;
            }
            break;
            case 2:
            cout<<"Dé el índice y la generación (los valores de la llave).\n";
            cin>>i>>g;
            Eliminado = Unordered_map_2.Eliminar(Llave(i, g));
            break;
            case 3:
            Unordered_map_2.Destruir();
            break;
            case 4:
            return 0;
            break;
            default:
            cout<<"Eso no es una opción.\n";
        }
        cout<<"Presiona una tecla para seguir.\n";
        cin.ignore();
        char Nada[44];
        cin.getline(Nada, 44);
    }
    cout<<"\033[2J\033[H";
    return 0;
}