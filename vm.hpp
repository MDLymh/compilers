#ifndef VM_HPP
#define VM_HPP

#include <string>
#include <vector>
#include <map>
#include <iostream>

class Registro {
private:
    int valor;
public:
    Registro(int v = 0) : valor(v) {}
    int obtener() const { return valor; }
    void establecer(int v) { valor = v; }
};

class Instruccion {
private:
    std::string nombre;
    std::vector<std::string> argumentos;
    std::string interpretacion; // CORRECCIÓN: Atributo faltante agregado
    int longitud;
public:
    // CORRECCIÓN: Se actualiza constructor para recibir la interpretación
    Instruccion(const std::string& n, const std::vector<std::string>& args = {}, const std::string& interp = "")
        : nombre(n), argumentos(args), interpretacion(interp), longitud(args.size()) {}
    
    std::string obtenerNombre() const { return nombre; }
    std::vector<std::string> obtenerArgumentos() const { return argumentos; }
    std::string obtenerInterpretacion() const { return interpretacion; } // CORRECCIÓN: Getter agregado
    int obtenerLongitud() const { return longitud; }
};

class MemoriaPrincipal {
private:
    std::vector<int> datos;
    static const int TAMANIO = 256;
public:
    MemoriaPrincipal() : datos(TAMANIO, 0) {}
    
    int leer(int direccion) const {
        if (direccion >= 0 && direccion < TAMANIO) {
            return datos[direccion];
        }
        return 0;
    }
    
    void escribir(int direccion, int valor) {
        if (direccion >= 0 && direccion < TAMANIO) {
            datos[direccion] = valor;
        }
    }
    
    int obtenerTamanio() const { return TAMANIO; }
};

class AnalizadorLexico {
public:
    bool esValido(const std::string& token) {
        if (token.empty()) return false;
        
        // CORRECCIÓN: Se agregan comillas como delimitador válido
        if (token == "," || token == ";" || token == "(" || token == ")" || token == "\"") {
            return true;
        }
        
        if (esNumero(token)) return true;
        if (esIdentificador(token)) return true;
        if (esPalabraReservada(token)) return true;
        
        return false;
    }
    
private:
    bool esNumero(const std::string& token) {
        if (token.empty()) return false;
        for (char c : token) {
            if (!std::isdigit(c)) return false;
        }
        return true;
    }
    
    bool esIdentificador(const std::string& token) {
        if (token.empty() || !std::isalpha(token[0])) return false;
        for (char c : token) {
            if (!std::isalnum(c)) return false;
        }
        return true;
    }
    
    bool esPalabraReservada(const std::string& token) {
        static const std::vector<std::string> palabras = {
            "START", "STOP", "MOVE", "ADD", "STO", "AL", "AH", "BL", "BH"
        };
        for (const auto& p : palabras) {
            if (token == p) return true;
        }
        return false;
    }
};

class CPU {
private:
    MemoriaPrincipal memoria;
    std::map<std::string, Registro> registros;
    int PC;
    std::string IR;
    int MAR;
    int MBR;
    int ACC;
    AnalizadorLexico analizador;
    std::vector<Instruccion> programa;
    int posicionPrograma;
    
    int extraerNumero(const std::string& s) {
        return std::stoi(s);
    }
    
public:
    CPU() : PC(0), IR(""), MAR(0), MBR(0), ACC(0), posicionPrograma(0) {
        registros["AL"] = Registro(0);
        registros["AH"] = Registro(0);
        registros["BL"] = Registro(0);
        registros["BH"] = Registro(0);
    }
    
    void cargarPrograma(const std::vector<Instruccion>& prog) {
        programa = prog;
        posicionPrograma = 0;
        PC = 1; // Ajustado a 1 para hacer match visual con la animación del slide, aunque lógicamente es índice 0
    }
    
    void escribirEnMemoria(int direccion, int valor) {
        memoria.escribir(direccion, valor);
    }
    
    int leerMemoria(int direccion) const {
        return memoria.leer(direccion);
    }
    
    void fetch() {
        std::cout << "\n=== FETCH ===" << std::endl;
        if (posicionPrograma < programa.size()) {
            IR = programa[posicionPrograma].obtenerNombre();
            MAR = posicionPrograma;
            MBR = posicionPrograma;
            std::cout << "IR = " << IR << std::endl;
            std::cout << "PC = " << PC << std::endl;
            std::cout << "MAR = " << MAR << std::endl;
            PC++;
            posicionPrograma++;
        } else {
            IR = "STOP";
        }
    }
    
    void decode() {
        std::cout << "\n=== DECODE ===" << std::endl;
        std::cout << "Instruccion: " << IR << std::endl;
        
        if (analizador.esValido(IR)) {
            std::cout << "Token valido" << std::endl;
        } else {
            std::cout << "Advertencia: Token posiblemente invalido" << std::endl;
        }
    }
    
    void execute() {
        std::cout << "\n=== EXECUTE ===" << std::endl;
        
        if (posicionPrograma == 0) return;
        
        // Extraemos la instrucción actual para leer su interpretación
        Instruccion instrActual = programa[posicionPrograma - 1];
        if (!instrActual.obtenerInterpretacion().empty()) {
            std::cout << "Interpretacion: " << instrActual.obtenerInterpretacion() << std::endl;
        }
        
        if (IR == "START") {
            std::cout << "Iniciando programa" << std::endl;
        }
        else if (IR == "STOP") {
            std::cout << "Deteniendo programa" << std::endl;
        }
        else if (IR == "MOVE" && posicionPrograma - 1 < programa.size()) {
            auto args = instrActual.obtenerArgumentos();
            if (args.size() >= 2) {
                std::string destino = args[0];
                std::string fuente = args[1];
                try {
                    // Operamos como direccionamiento inmediato según los gráficos de prueba
                    int valor = extraerNumero(fuente);
                    setRegistro(destino, valor);
                    MBR = valor;
                    std::cout << "MOVE: " << destino << " = " << valor << std::endl;
                } catch (...) {
                    std::cout << "MOVE invalido" << std::endl;
                }
            }
        }
        else if (IR == "ADD" && posicionPrograma - 1 < programa.size()) {
            auto args = instrActual.obtenerArgumentos();
            if (args.size() >= 2) {
                std::string reg1 = args[0];
                std::string reg2 = args[1];
                int val1 = obtenerRegistro(reg1);
                int val2 = obtenerRegistro(reg2);
                ACC = val1 + val2;
                std::cout << "ADD: " << reg1 << "(" << val1 << ") + " << reg2 << "(" << val2 << ") = " << ACC << std::endl;
            }
        }
        else if (IR == "STO" && posicionPrograma - 1 < programa.size()) {
            auto args = instrActual.obtenerArgumentos();
            if (args.size() >= 1) {
                try {
                    int direccion = extraerNumero(args[0]);
                    escribirEnMemoria(direccion, ACC);
                    std::cout << "STO: Guardando ACC(" << ACC << ") en memoria[" << direccion << "]" << std::endl;
                } catch (...) {
                    std::cout << "STO invalido" << std::endl;
                }
            }
        }
    }
    
    void imprimirEstado() {
        std::cout << "\n--- ESTADO DEL SISTEMA ---" << std::endl;
        std::cout << "PC (Program Counter): " << PC << std::endl;
        std::cout << "IR (Instruction Register): " << IR << std::endl;
        std::cout << "ACC (Accumulator): " << ACC << std::endl;
        std::cout << "MAR (Memory Address Register): " << MAR << std::endl;
        std::cout << "MBR (Memory Buffer Register): " << MBR << std::endl;
        std::cout << "AL: " << registros["AL"].obtener() << std::endl;
        std::cout << "AH: " << registros["AH"].obtener() << std::endl;
        std::cout << "BL: " << registros["BL"].obtener() << std::endl;
        std::cout << "BH: " << registros["BH"].obtener() << std::endl;
    }
    
    void setRegistro(const std::string& nombre, int valor) {
        if (registros.find(nombre) != registros.end()) {
            registros[nombre].establecer(valor);
        }
    }
    
    int obtenerRegistro(const std::string& nombre) const {
        auto it = registros.find(nombre);
        if (it != registros.end()) {
            return it->second.obtener();
        }
        return 0;
    }
    
    void setACC(int valor) { ACC = valor; }
    int obtenerACC() const { return ACC; }
    
    void ejecutar() {
        while (IR != "STOP") {
            fetch();
            decode();
            execute();
            imprimirEstado();
            
            if (IR == "STOP") break;
        }
    }
};

#endif