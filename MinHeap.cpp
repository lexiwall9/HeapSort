#include<iostream>
#include<vector>
using namespace std;

class MontonMinimo{
private:
    vector<int> heap;

    int padre(int i){
        return(i-1)/2;
    }

    int hijoIzquierdo(int i){
        return(2*i)+1;
    }

    int hijoDerecho(int i){
        return(2*i)+2;
    }

    bool esHoja(int i){
        return hijoIzquierdo(i)>=heap.size()&&hijoDerecho(i)>=heap.size();
    }

    void intercambiar(int i,int j){
        int temp=heap[i];
        heap[i]=heap[j];
        heap[j]=temp;
    }

    void heapify(int i){
        int menor=i;
        int izquierdo=hijoIzquierdo(i);
        int derecho=hijoDerecho(i);

        if(izquierdo<heap.size()&&heap[izquierdo]<heap[menor]){
            menor=izquierdo;
        }

        if(derecho<heap.size()&&heap[derecho]<heap[menor]){
            menor=derecho;
        }

        if(menor!=i){
            intercambiar(i,menor);
            heapify(menor);
        }
    }

public:
    void insertar(int elemento){
        heap.push_back(elemento);
        int actual=heap.size()-1;

        while(actual>0&&heap[actual]<heap[padre(actual)]){
            intercambiar(actual,padre(actual));
            actual=padre(actual);
        }
    }

    int eliminar(){
        if(heap.size()==0){
            cout<<"El monton esta vacio"<<endl;
            return-1;
        }

        int raiz=heap[0];
        heap[0]=heap.back();
        heap.pop_back();
        heapify(0);
        return raiz;
    }

    void mostrar(){
        for(int i=0;i<heap.size();i++){
            cout<<heap[i]<<" ";
        }
        cout<<endl;
    }

    void mostrarArbol(){
        if(heap.empty()){
            cout<<"El monton esta vacio"<<endl;
            return;
        }

        int nivel=0;
        for(int i=0;i<heap.size();i++){
            if(i==(1<<nivel)-1){
                cout<<endl;
                nivel++;
            }
            cout<<heap[i]<<" ";
        }
        cout<<endl;
    }

    void agregar(int elemento){
        insertar(elemento);
    }

    bool remover(int elemento){
        for(int i=0;i<heap.size();i++){
            if(heap[i]==elemento){
                intercambiar(i,heap.size()-1);
                heap.pop_back();
                heapify(i);
                return true;
            }
        }
        return false;
    }

    int verCabeza(){
        if(heap.empty()){
            return-1;
        }
        return heap[0];
    }

    int extraerCabeza(){
        return eliminar();
    }

    bool contiene(int elemento){
        for(int val:heap){
            if(val==elemento){
                return true;
            }
        }
        return false;
    }

    int tamano(){
        return heap.size();
    }
};

int main(){
    MontonMinimo monton;
    int opcion,valor;

    do{
        cout<<"\nMenu:\n";
        cout<<"1. Insertar\n";
        cout<<"2. Eliminar minimo (raiz)\n";
        cout<<"3. Mostrar monton\n";
        cout<<"4. Agregar\n";
        cout<<"5. Remover\n";
        cout<<"6. Ver cabeza\n";
        cout<<"7. Extraer cabeza\n";
        cout<<"8. Contiene\n";
        cout<<"9. Tamano\n";
        cout<<"10. Salir\n";
        cout<<"Ingrese su opcion: ";
        cin>>opcion;

        switch(opcion){
        case 1:{
            cout<<"Ingrese valores a insertar (escriba salir para terminar):\n";
            string input;
            while(true){
                cout<<"Valor a insertar: ";
                cin>>input;

                if(input=="salir"){
                    break;
                }

                try{
                    valor=stoi(input);
                    monton.insertar(valor);
                    cout<<"Valor insertado: "<<valor<<endl;
                }catch(invalid_argument&e){
                    cout<<"Entrada invalida"<<endl;
                }
            }
            break;
        }
        case 2:{
            cout<<"Eliminando minimo"<<endl;
            int minValor=monton.eliminar();
            if(minValor!=-1)
                cout<<"Valor eliminado: "<<minValor<<endl;
            break;
        }
        case 3:
            cout<<"Monton actual: ";
            monton.mostrar();
            break;
        case 4:
            cout<<"Ingrese valor a agregar: ";
            cin>>valor;
            monton.agregar(valor);
            cout<<"Valor agregado"<<endl;
            break;
        case 5:
            cout<<"Ingrese valor a remover: ";
            cin>>valor;
            if(monton.remover(valor))
                cout<<"Valor removido"<<endl;
            else
                cout<<"Valor no encontrado"<<endl;
            break;
        case 6:{
            int cabeza=monton.verCabeza();
            if(cabeza==-1)
                cout<<"La cola esta vacia"<<endl;
            else
                cout<<"Cabeza: "<<cabeza<<endl;
            break;
        }
        case 7:{
            int extraido=monton.extraerCabeza();
            if(extraido==-1)
                cout<<"La cola esta vacia"<<endl;
            else
                cout<<"Valor extraido: "<<extraido<<endl;
            break;
        }
        case 8:
            cout<<"Ingrese valor a verificar: ";
            cin>>valor;
            if(monton.contiene(valor))
                cout<<"Verdadero"<<endl;
            else
                cout<<"Falso"<<endl;
            break;
        case 9:
            cout<<"Tamano: "<<monton.tamano()<<endl;
            break;
        case 10:
            cout<<"Saliendo del programa"<<endl;
            break;
        default:
            cout<<"Opcion invalida"<<endl;
        }
    }while(opcion!=10);

    return 0;
}
