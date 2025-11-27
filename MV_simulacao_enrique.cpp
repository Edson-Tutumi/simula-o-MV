#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <ctime>
#include <cstdlib>
#define maxFrames 5
#define maxTLB 3
#define tamPag 4

using namespace std;

queue<int> FIFOpagina; //FIFO das indices
queue<int> FIFOsegmento; //FIFO dos segmentos
queue<int> FIFOTLB; //FIFO da TLB (uau ninguem esperava essa)
queue<int> FIFOTLBsegmento; //precisa dessa fifo para remover o mais antigo, pois para acessá-lo se precisa do segmento e da pagina

int framesOcupados=0;//para saber quando enche a RAM

//-------------------------------------StructTLB,Segmento,Pagina-----------------------------------------//
struct TLBs{
    unordered_map<int, int> TLB;
};
//-------------------------------------StructTLB,Segmento,Pagina-----------------------------------------//

//-------------------------------------StructTabelaPaginacao-----------------------------------------//
struct eV{
    int enderecoReal;
};

struct TabelaPaginacao{
    vector<eV> enderecoVirtual;
};

void constroiTabelaPaginacao(vector<TabelaPaginacao>& tabelaPaginacao){
    srand(time(NULL));
    
    for(int i=0; i<tabelaPaginacao.size(); i++){
        for(int j=0; j<tabelaPaginacao[i].enderecoVirtual.size(); j++){
            tabelaPaginacao[i].enderecoVirtual[j].enderecoReal = rand();
        }
    }
}
//-------------------------------------StructTabelaPaginacao-----------------------------------------//

//-------------------------------------StructSegmentos,Pagina,Frame-----------------------------------------//
struct Pagina{
    int quadro;
};

struct Segmento{
    vector<Pagina> indices;
};

void esvaziaRAM(vector<Segmento>& tabelaSegmentos){
    for(int i=0; i<tabelaSegmentos.size(); i++){
        for(int j=0; j<tabelaSegmentos[i].indices.size(); j++){
            tabelaSegmentos[i].indices[j].quadro = 0;
        }
    }
}
//-------------------------------------StructSegmentosPaginaFrame-----------------------------------------//

//-------------------------------------VerificaTLB-----------------------------------------//
void verificaTLB(int endereco, int segmento, vector<TabelaPaginacao>& tabelaPaginacao, vector<TLBs> &TLBsegmento, int escolha){
    if(TLBsegmento[segmento].TLB.find(endereco) != TLBsegmento[segmento].TLB.end()){
        cout << "Esta na TLB" << endl;
    }
    else{
        if(FIFOTLB.size() >= maxTLB){
            cout << "Nao esta na TLB mas vamos retirar o endereco mais antigo" << endl;
            
            TLBsegmento[FIFOTLBsegmento.front()].TLB.erase(FIFOTLB.front());
            FIFOTLB.pop();
            FIFOTLBsegmento.pop();
            TLBsegmento[segmento].TLB[endereco] = tabelaPaginacao[segmento].enderecoVirtual[endereco].enderecoReal;
            FIFOTLB.push(endereco);
            FIFOTLBsegmento.push(segmento);
            
            cout << "Agora esta na TLB" << endl;
        }
        else{
            cout << "Nao esta na TLB" << endl;
            
            TLBsegmento[segmento].TLB[endereco] = tabelaPaginacao[segmento].enderecoVirtual[endereco].enderecoReal;
            FIFOTLB.push(endereco);
            FIFOTLBsegmento.push(segmento);
            
            cout << "Agora esta na TLB" << endl;
        }
    }
}
//-------------------------------------VerificaTLB-----------------------------------------//

//-------------------------------------MostraTLB-----------------------------------------//
void mostraTLB(vector<TLBs> TLBsegmento, int escolha){
    for(int j=0; j<TLBsegmento.size(); j++){
        for (auto it = TLBsegmento[j].TLB.begin(); it != TLBsegmento[j].TLB.end(); ++it) {
            if(escolha == 1){
                cout << "| " << "S" << j << "I" << it->first << " = " << it->second << " |" << endl;
            }
            else{
                cout << "| " << "P" << j << "I" << it->first << " = " << it->second << " |" << endl;
            }
        }
    }
}
//-------------------------------------MostraTLB-----------------------------------------//

//-------------------------------------VerificaMP-----------------------------------------//
void verificaMP(int segmento, int pagina, vector<Segmento>& tabelaSegmentos, int escolha){
    if(tabelaSegmentos[segmento].indices[pagina].quadro == 1){
        if(escolha == 1){
            cout << "O indice " << pagina << " do segmento " << segmento << " esta na memoria RAM" << endl;
        }
        else{
            cout << "O indice " << pagina << " da pagina " << segmento << " esta na memoria RAM" << endl;
        }
    }
    else{
        cout << "Nao esta na memoria ram, colocando-a" << endl;
        
        if(framesOcupados < maxFrames){
            framesOcupados++;
            if(escolha == 1){
                cout << "O indice " << pagina << " do segmento " << segmento << " foi colocada na RAM" << endl;
            }
            else{
                cout << "O indice " << pagina << " da pagina " << segmento << " foi colocada na RAM" << endl;
            }
            tabelaSegmentos[segmento].indices[pagina].quadro = 1;
            
            FIFOsegmento.push(segmento);
            FIFOpagina.push(pagina);
        }
        else{
            cout << "Como a RAM estava cheia vamos remover a pagina mais antiga" << endl;
            if(escolha == 1){
                cout << "O indice " << FIFOpagina.front() << " do segmento " << FIFOsegmento.front() << " foi removida da RAM" << endl;
            }
            else{
                cout << "O indice " << FIFOpagina.front() << " da pagina " << FIFOsegmento.front() << " foi removida da RAM" << endl;
            }
            tabelaSegmentos[FIFOsegmento.front()].indices[FIFOpagina.front()].quadro = 0; //tira o mais antigo
            
            FIFOsegmento.pop();
            FIFOpagina.pop();
            if(escolha == 1){
                cout << "O indice " << pagina << " do segmento " << segmento << " foi colocada na RAM" << endl;
            }
            else{
                cout << "O indice " << pagina << " da pagina " << segmento << " foi colocada na RAM" << endl;
            }
            tabelaSegmentos[segmento].indices[pagina].quadro = 1;
        }
    }
}
//-------------------------------------VerificaMP-----------------------------------------//

//-------------------------------------MostraTabelas-----------------------------------------//
void mostraTabelaSegmentos(vector<Segmento> tabelaSegmentos, int escolha){
    for(int i=0; i<tabelaSegmentos.size(); i++){
        if(escolha == 1){
            cout << "segmento:" << i << " ";
        }
        else{
            cout << "pagina:" << i << " "; 
        }
        for(int j=0; j<tabelaSegmentos[i].indices.size(); j++){
            if(escolha == 1){
                cout << "indice:" << j << "," << tabelaSegmentos[i].indices[j].quadro << " ";
            }
            else{
                cout << "indice:" << j << "," << tabelaSegmentos[i].indices[j].quadro << " ";
            }
        }
        cout << endl;
    }
}

void mostraTabelaPaginacao(vector<TabelaPaginacao> tabelaPaginacao, int escolha){
    for(int i=0; i<tabelaPaginacao.size(); i++){
        cout << "------------------------------------------------" << endl;
        if(escolha == 1){
            cout << "tabela do segmento:" << i << endl;
        }
        else{
            cout << "tabela da pagina:" << i << endl;
        }
        for(int j=0; j<tabelaPaginacao[i].enderecoVirtual.size(); j++){
            if(escolha == 1){
                cout << " | " << "virtual:" << j << ", real:" << tabelaPaginacao[i].enderecoVirtual[j].enderecoReal << " | " << endl;
            }
            else{
                cout << " | " << "virtual:" << j << ", real:" << tabelaPaginacao[i].enderecoVirtual[j].enderecoReal << " | " << endl;
            }
        }
        cout << "------------------------------------------------" << endl;
        cout << endl;
    }
}
//-------------------------------------MostraTabelas-----------------------------------------//

int main(){
    //-----------------------------------------------Setup------------------------------------------------//
    //-----------------------------------------------Setup------------------------------------------------//
    int framesOcupados = 0;
    while(true){
        int escolha;
        cin >> escolha;
        if(escolha == 1){
            
            int numPaginas;
            cout << "Quantidade de segmentos: ";
            cin >> numPaginas;
        
            vector<Segmento> tabelaSegmentos(numPaginas);
            vector<TabelaPaginacao> tabelaPaginacao(numPaginas);
        
            for (int i = 0; i < numPaginas; i++) {
                int numindices;
                cout << "Quantidade de indices no segmento " << i << ": ";
                cin >> numindices;
        
                tabelaSegmentos[i].indices = vector<Pagina>(numindices);
                tabelaPaginacao[i].enderecoVirtual = vector<eV>(numindices);
            }
            
            esvaziaRAM(tabelaSegmentos);
            
            constroiTabelaPaginacao(tabelaPaginacao);
            cout << endl;
            mostraTabelaSegmentos(tabelaSegmentos,escolha);
            cout << endl;
            mostraTabelaPaginacao(tabelaPaginacao,escolha);
            
            vector<TLBs> TLBsegmento(numPaginas);
    
            bool funf1 = true;
            
            while(funf1){
                int segmento;
                int indice;
                bool existe = true;
                
                cout << "---------------------------------------------------" << endl;
                
                cout << "Digite qual endereco (segmento,pagina) a cpu requisita respectivamente: ";
                
                cin >> segmento;
                cin >> indice;
                
                if(segmento == -1){
                    funf1 = false;
                }
                
                if(segmento >= tabelaSegmentos.size()){
                    cout << "Esse segmento nao existe" << endl;
                    existe = false;
                }
                if(indice >= tabelaSegmentos[segmento].indices.size()){
                    cout << "Esse indice nao existe" << endl;
                    existe = false;
                }
                
                if(existe){
                    cout << endl;
                    verificaTLB(indice,segmento,tabelaPaginacao,TLBsegmento,escolha);
                    cout << endl;
                    mostraTLB(TLBsegmento,escolha);
                    cout << endl;
                    verificaMP(segmento,indice,tabelaSegmentos,escolha);
                    cout << endl;
                    mostraTabelaSegmentos(tabelaSegmentos,escolha);
                    cout << endl;
                }
            }
        }
        else{
            int numPaginas;
            cout << "Quantidade de paginas: ";
            cin >> numPaginas;
        
            vector<Segmento> tabelaSegmentos(numPaginas);
            vector<TabelaPaginacao> tabelaPaginacao(numPaginas);
        
            for (int i = 0; i < numPaginas; i++) {
                int numindices = tamPag;
                cout << "Quantidade de indices na pagina " << i << ": ";
        
                tabelaSegmentos[i].indices = vector<Pagina>(numindices);
                tabelaPaginacao[i].enderecoVirtual = vector<eV>(numindices);
            }
            
            esvaziaRAM(tabelaSegmentos);
            
            constroiTabelaPaginacao(tabelaPaginacao);
            cout << endl;
            mostraTabelaSegmentos(tabelaSegmentos,escolha);
            cout << endl;
            mostraTabelaPaginacao(tabelaPaginacao,escolha);
            
            vector<TLBs> TLBsegmento(numPaginas);
                
            bool funf = true;
            while(funf){
                int endereco;
                int indice;
                bool existe = true;
                
                cout << "---------------------------------------------------" << endl;
                
                cout << "Digite qual endereco a cpu requisita respectivamente: ";
                
                cin >> endereco;
                cin >> indice;
                
                if(endereco == -1){
                    funf = false;
                }
                
                if(endereco >= tabelaSegmentos.size()){
                    cout << "Esse endereco nao existe" << endl;
                    existe = false;
                }
                if(indice >= tabelaSegmentos[endereco].indices.size()){
                    cout << "Esse indice nao existe" << endl;
                    existe = false;
                }
                
                if(existe){
                    cout << endl;
                    verificaTLB(indice,endereco,tabelaPaginacao,TLBsegmento,escolha);
                    cout << endl;
                    mostraTLB(TLBsegmento,escolha);
                    cout << endl;
                    verificaMP(endereco,indice,tabelaSegmentos,escolha);
                    cout << endl;
                    mostraTabelaSegmentos(tabelaSegmentos,escolha);
                    cout << endl;
                }
            }
        }
    }
}