#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <ctime>
#include <cstdlib>
#define maxFrames 5
#define maxTLB 3

using namespace std;

queue<int> FIFOpagina; //FIFO das paginas
queue<int> FIFOsegmento; //FIFO dos segmentos
queue<int> FIFOTLB; //FIFO da TLB (uau ninguem esperava essa)
queue<int> FIFOTLBsegmento; //precisa dessa fifo para remover o mais antigo, pois para acessá-lo se precisa do segmento e da pagina

//-------------------------------------StructTLB,Segmento,Pagina-----------------------------------------//
struct TLBs{
    unordered_map<int, int> TLB;
};
//-------------------------------------StructTLB,Segmento,Pagina-----------------------------------------//

int framesOcupados=0;//para saber quando enche a RAM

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
    vector<Pagina> paginas;
};

void esvaziaRAM(vector<Segmento>& tabelaSegmentos){
    for(int i=0; i<tabelaSegmentos.size(); i++){
        for(int j=0; j<tabelaSegmentos[i].paginas.size(); j++){
            tabelaSegmentos[i].paginas[j].quadro = 0;
        }
    }
}
//-------------------------------------StructSegmentosPaginaFrame-----------------------------------------//

//-------------------------------------VerificaTLB-----------------------------------------//
void verificaTLB(int endereco, int segmento, vector<TabelaPaginacao>& tabelaPaginacao, vector<TLBs> &TLBsegmento){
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
void mostraTLB(vector<TLBs> TLBsegmento){
    for(int j=0; j<TLBsegmento.size(); j++){
        for (auto it = TLBsegmento[j].TLB.begin(); it != TLBsegmento[j].TLB.end(); ++it) {
            cout << "| " << "S" << j << "P" << it->first << " = " << it->second << " |" << endl;
        }
    }
}
//-------------------------------------MostraTLB-----------------------------------------//

//-------------------------------------VerificaMP-----------------------------------------//
void verificaMP(int segmento, int pagina, vector<Segmento>& tabelaSegmentos){
    if(tabelaSegmentos[segmento].paginas[pagina].quadro == 1){
        cout << "A pagina " << pagina << " do segmento " << segmento << " esta na memoria RAM" << endl;
    }
    else{
        cout << "Nao esta na memoria ram, colocando-a" << endl;
        
        if(framesOcupados < maxFrames){
            framesOcupados++;
            
            cout << "A pagina " << pagina << " do segmento " << segmento << " foi colocada na RAM" << endl;
            
            tabelaSegmentos[segmento].paginas[pagina].quadro = 1;
            
            FIFOsegmento.push(segmento);
            FIFOpagina.push(pagina);
        }
        else{
            cout << "Como a RAM estava cheia vamos remover a pagina mais antiga" << endl;
            
            cout << "A pagina " << FIFOpagina.front() << " do segmento " << FIFOsegmento.front() << " foi removida da RAM" << endl;
            
            tabelaSegmentos[FIFOsegmento.front()].paginas[FIFOpagina.front()].quadro = 0; //tira o mais antigo
            
            FIFOsegmento.pop();
            FIFOpagina.pop();
            
            cout << "A pagina " << pagina << " do segmento " << segmento << " foi colocada na RAM" << endl;
            
            tabelaSegmentos[segmento].paginas[pagina].quadro = 1;
        }
    }
}
//-------------------------------------VerificaMP-----------------------------------------//

//-------------------------------------MostraTabelas-----------------------------------------//
void mostraTabelaSegmentos(vector<Segmento> tabelaSegmentos){
    for(int i=0; i<tabelaSegmentos.size(); i++){
        cout << "segmento:" << i << " ";
        for(int j=0; j<tabelaSegmentos[i].paginas.size(); j++){
            cout << "pagina:" << j << "," << tabelaSegmentos[i].paginas[j].quadro << " ";
        }
        cout << endl;
    }
}

void mostraTabelaPaginacao(vector<TabelaPaginacao> tabelaPaginacao){
    for(int i=0; i<tabelaPaginacao.size(); i++){
        cout << "------------------------------------------------" << endl;
        cout << "tabela do segmento:" << i << endl;
        for(int j=0; j<tabelaPaginacao[i].enderecoVirtual.size(); j++){
            cout << " | " << "virtual:" << j << ", real:" << tabelaPaginacao[i].enderecoVirtual[j].enderecoReal << " | " << endl;
        }
        cout << "------------------------------------------------" << endl;
        cout << endl;
    }
}
//-------------------------------------MostraTabelas-----------------------------------------//

int main(){
    //-----------------------------------------------Setup------------------------------------------------//
    int numSegmentos;
    cout << "Quantidade de segmentos: ";
    cin >> numSegmentos;

    vector<Segmento> tabelaSegmentos(numSegmentos);
    vector<TabelaPaginacao> tabelaPaginacao(numSegmentos);

    for (int i = 0; i < numSegmentos; i++) {
        int numPaginas;
        cout << "Quantidade de paginas no segmento " << i << ": ";
        cin >> numPaginas;

        tabelaSegmentos[i].paginas = vector<Pagina>(numPaginas);
        tabelaPaginacao[i].enderecoVirtual = vector<eV>(numPaginas);
    }
    
    esvaziaRAM(tabelaSegmentos);
    
    constroiTabelaPaginacao(tabelaPaginacao);
    cout << endl;
    mostraTabelaSegmentos(tabelaSegmentos);
    cout << endl;
    mostraTabelaPaginacao(tabelaPaginacao);
    
    vector<TLBs> TLBsegmento(numSegmentos);
    
    //-----------------------------------------------Setup------------------------------------------------//
    int framesOcupados = 0;
    while(true){
        int segmento;
        int pagina;
        bool existe = true;
        
        cout << "---------------------------------------------------" << endl;
        
        cout << "Digite qual endereco (segmento,pagina) a cpu requisita respectivamente: ";
        
        cin >> segmento;
        cin >> pagina;
        
        if(segmento >= tabelaSegmentos.size()){
            cout << "Esse segmento nao existe" << endl;
            existe = false;
        }
        if(pagina >= tabelaSegmentos[segmento].paginas.size()){
            cout << "Essa pagina nao existe" << endl;
            existe = false;
        }
        
        if(existe){
            cout << endl;
            verificaTLB(pagina,segmento,tabelaPaginacao,TLBsegmento);
            cout << endl;
            mostraTLB(TLBsegmento);
            cout << endl;
            verificaMP(segmento,pagina,tabelaSegmentos);
            cout << endl;
            mostraTabelaSegmentos(tabelaSegmentos);
            cout << endl;
        }
    }
}