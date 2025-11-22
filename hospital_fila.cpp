#include <iostream>
#include <queue>
#include <string>
#include <iomanip>

using namespace std;

struct Paciente {
    string senha;
    int hora_chegada;
    int min_chegada;
};

int calculaMinutos(int h, int m) {
    return h * 60 + m;
}

int char_test(int ch) {
    return ch > 127;
}

int main() {
    queue<Paciente> filaV, filaA, filaD, filaB;
    
    int total_atendidos = 0;
    int atendidos_V = 0, atendidos_A = 0, atendidos_D = 0, atendidos_B = 0;
    int pico_lotacao = 0;
    int espera_maxima = 0;
    
    char comando;
    
    while(cin >> comando) {
        if(comando == 'C') {
            string senha, prior;
            int hh, mm;
            cin >> senha >> prior >> hh >> mm;
            
            Paciente p;
            p.senha = senha;
            p.hora_chegada = hh;
            p.min_chegada = mm;
            
            if(prior == "V") {
                filaV.push(p);
            } else if(prior == "A") {
                filaA.push(p);
            } else if(prior == "D") {
                filaD.push(p);
            } else if(prior == "B") {
                filaB.push(p);
            }
            
            int total_nas_filas = filaV.size() + filaA.size() + filaD.size() + filaB.size();
            if(total_nas_filas > pico_lotacao) {
                pico_lotacao = total_nas_filas;
            }
            
        } else if(comando == 'A') {
            int hh, mm;
            cin >> hh >> mm;
            
            if(filaV.empty() && filaA.empty() && filaD.empty() && filaB.empty()) {
                cout << setfill('0') << setw(2) << hh << " " 
                     << setw(2) << mm << " Sem pacientes aguardando atendimento" << endl;
            } else {
                Paciente atendido;
                bool encontrou = false;
                
                if(!filaV.empty()) {
                    atendido = filaV.front();
                    filaV.pop();
                    atendidos_V++;
                    encontrou = true;
                } else if(!filaA.empty()) {
                    atendido = filaA.front();
                    filaA.pop();
                    atendidos_A++;
                    encontrou = true;
                } else if(!filaD.empty()) {
                    atendido = filaD.front();
                    filaD.pop();
                    atendidos_D++;
                    encontrou = true;
                } else if(!filaB.empty()) {
                    atendido = filaB.front();
                    filaB.pop();
                    atendidos_B++;
                    encontrou = true;
                }
                
                if(encontrou) {
                    total_atendidos++;
                    
                    int tempo_chegada = calculaMinutos(atendido.hora_chegada, atendido.min_chegada);
                    int tempo_atendimento = calculaMinutos(hh, mm);
                    int espera = tempo_atendimento - tempo_chegada;
                    
                    if(espera > espera_maxima) {
                        espera_maxima = espera;
                    }
                }
            }
            
        } else if(comando == 'D') {
            cout << "V:" << filaV.size() 
                 << " A:" << filaA.size() 
                 << " D:" << filaD.size() 
                 << " B:" << filaB.size() 
                 << " | Atendidos:" << total_atendidos << endl;
                 
        } else if(comando == 'Q') {
            cout << "--- RELATÓRIO FINAL ---" << endl;
            cout << "Total atendidos: " << total_atendidos << endl;
            cout << "Por prioridade: V=" << atendidos_V 
                 << " A=" << atendidos_A 
                 << " D=" << atendidos_D 
                 << " B=" << atendidos_B << endl;
            cout << "Pico de lotação: " << pico_lotacao << endl;
            cout << "Espera máxima: " << espera_maxima << " min" << endl;
            break;
        }
    }
    
    return 0;
}