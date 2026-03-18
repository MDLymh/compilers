#include "vm.hpp"
#include <iostream>
#include <iomanip>

void linea(char c = '=', int n = 60) {
    for(int i = 0; i < n; i++) std::cout << c;
    std::cout << "\n";
}

void titulo(const std::string& t) {
    std::cout << "\n";
    linea();
    std::cout << std::setw((60 + t.length()) / 2) << t << "\n";
    linea();
    std::cout << "\n";
}

int ejecutarPrueba(const std::string& nombre, const std::vector<Instruccion>& programa, 
                   int valorEsperado, int direccionMemoria = -1) {
    std::cout << "TEST: " << nombre << "\n";
    std::cout << "-" << std::string(nombre.length() + 6, '-') << "\n";
    
    CPU cpu;
    cpu.cargarPrograma(programa);
    cpu.ejecutar();
    
    int resultado = cpu.obtenerACC();
    bool exitoso = (resultado == valorEsperado);
    
    if (direccionMemoria != -1) {
        exitoso = exitoso && (cpu.leerMemoria(direccionMemoria) == valorEsperado);
    }
    
    std::cout << "Esperado: " << valorEsperado << " | Obtenido: " << resultado << "\n";
    if (direccionMemoria != -1) {
        std::cout << "Memoria[" << direccionMemoria << "]: " << cpu.leerMemoria(direccionMemoria) << "\n";
    }
    std::cout << "Estado: " << (exitoso ? "EXITOSO" : "FALLIDO") << "\n\n";
    
    return exitoso ? 1 : 0;
}

int main() {
    titulo("SUITE COMPLETA DE PRUEBAS - MAQUINA VIRTUAL");
    
    int testsPasados = 0;
    int testsTotales = 0;
    
    std::cout << "MODULO 1: PRUEBAS BASICAS\n";
    linea('-');
    std::cout << "\n";
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "6"}));
        prog.push_back(Instruccion("MOVE", {"BL", "7"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"8"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Operacion basica (6+7=13)", prog, 13, 8);
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "15"}));
        prog.push_back(Instruccion("MOVE", {"BL", "25"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"20"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Valores mayores (15+25=40)", prog, 40, 20);
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "0"}));
        prog.push_back(Instruccion("MOVE", {"BL", "0"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"30"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Valores cero (0+0=0)", prog, 0, 30);
    }
    
    std::cout << "\nMODULO 2: PRUEBAS OPERACIONALES\n";
    linea('-');
    std::cout << "\n";
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "42"}));
        prog.push_back(Instruccion("STOP"));
        
        CPU cpu;
        cpu.cargarPrograma(prog);
        cpu.ejecutar();
        
        std::cout << "TEST: Carga en registro AL\n";
        std::cout << "-" << std::string(27, '-') << "\n";
        std::cout << "Valor cargado en AL: " << cpu.obtenerRegistro("AL") << "\n";
        std::cout << "Esperado: 42\n";
        bool exitoso = (cpu.obtenerRegistro("AL") == 42);
        std::cout << "Estado: " << (exitoso ? "EXITOSO" : "FALLIDO") << "\n\n";
        testsPasados += exitoso ? 1 : 0;
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "10"}));
        prog.push_back(Instruccion("MOVE", {"BL", "20"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STOP"));
        
        CPU cpu;
        cpu.cargarPrograma(prog);
        cpu.ejecutar();
        
        std::cout << "TEST: Adicion de registros\n";
        std::cout << "-" << std::string(27, '-') << "\n";
        std::cout << "AL: " << cpu.obtenerRegistro("AL") << " BL: " << cpu.obtenerRegistro("BL") << "\n";
        std::cout << "ACC (resultado): " << cpu.obtenerACC() << "\n";
        std::cout << "Esperado: 30\n";
        bool exitoso = (cpu.obtenerACC() == 30);
        std::cout << "Estado: " << (exitoso ? "EXITOSO" : "FALLIDO") << "\n\n";
        testsPasados += exitoso ? 1 : 0;
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "5"}));
        prog.push_back(Instruccion("MOVE", {"BL", "3"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"50"}));
        prog.push_back(Instruccion("STOP"));
        
        CPU cpu;
        cpu.cargarPrograma(prog);
        cpu.ejecutar();
        
        std::cout << "TEST: Almacenamiento en memoria\n";
        std::cout << "-" << std::string(32, '-') << "\n";
        std::cout << "ACC: " << cpu.obtenerACC() << " Memoria[50]: " << cpu.leerMemoria(50) << "\n";
        std::cout << "Esperado: 8\n";
        bool exitoso = (cpu.leerMemoria(50) == 8);
        std::cout << "Estado: " << (exitoso ? "EXITOSO" : "FALLIDO") << "\n\n";
        testsPasados += exitoso ? 1 : 0;
    }
    
    std::cout << "\nMODULO 3: PRUEBAS DE CICLO COMPLETO\n";
    linea('-');
    std::cout << "\n";
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "100"}));
        prog.push_back(Instruccion("MOVE", {"BL", "50"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"100"}));
        prog.push_back(Instruccion("STOP"));
        
        CPU cpu;
        cpu.cargarPrograma(prog);
        cpu.ejecutar();
        
        std::cout << "TEST: Ciclo completo Fetch-Decode-Execute\n";
        std::cout << "-" << std::string(40, '-') << "\n";
        std::cout << "AL: " << cpu.obtenerRegistro("AL") << " BL: " << cpu.obtenerRegistro("BL") << "\n";
        std::cout << "ACC: " << cpu.obtenerACC() << " Memoria[100]: " << cpu.leerMemoria(100) << "\n";
        std::cout << "Esperado: 150\n";
        bool exitoso = (cpu.obtenerACC() == 150 && cpu.leerMemoria(100) == 150);
        std::cout << "Estado: " << (exitoso ? "EXITOSO" : "FALLIDO") << "\n\n";
        testsPasados += exitoso ? 1 : 0;
    }
    
    std::cout << "\nMODULO 4: PRUEBAS DE OPERACIONES ESPECIALES\n";
    linea('-');
    std::cout << "\n";
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "1"}));
        prog.push_back(Instruccion("MOVE", {"BL", "1"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Suma minima (1+1=2)", prog, 2);
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "99"}));
        prog.push_back(Instruccion("MOVE", {"BL", "99"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Suma grande (99+99=198)", prog, 198);
    }
    
    testsTotales++;
    {
        std::vector<Instruccion> prog;
        prog.push_back(Instruccion("START"));
        prog.push_back(Instruccion("MOVE", {"AL", "50"}));
        prog.push_back(Instruccion("MOVE", {"BH", "25"}));
        prog.push_back(Instruccion("MOVE", {"BL", "75"}));
        prog.push_back(Instruccion("ADD", {"AL", "BL"}));
        prog.push_back(Instruccion("STO", {"200"}));
        prog.push_back(Instruccion("STOP"));
        
        testsPasados += ejecutarPrueba("Multiples registros (50+75=125)", prog, 125, 200);
    }
    
    titulo("RESUMEN FINAL");
    
    std::cout << "Total de Pruebas: " << testsTotales << "\n";
    std::cout << "Pruebas Exitosas: " << testsPasados << "\n";
    std::cout << "Pruebas Fallidas: " << (testsTotales - testsPasados) << "\n";
    std::cout << "Porcentaje: " << std::fixed << std::setprecision(1) 
              << (testsPasados * 100.0 / testsTotales) << "%\n";
    std::cout << "\nEstado: " << (testsPasados == testsTotales ? "TODAS LAS PRUEBAS EXITOSAS" : "ALGUNAS PRUEBAS FALLARON") << "\n";
    
    linea();
    std::cout << "\n";
    
    return testsPasados == testsTotales ? 0 : 1;
}
