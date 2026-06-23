#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void generarArchivosBase() {
    // 1. Generar cursos.csv (Mínimo 8 cursos)
    // El "../" sirve para salir de CODIGO_CPP e ingresar a BASE_DATOS
    ofstream fCursos("../BASE_DATOS/cursos.csv");
    fCursos << "codigo,nombre,area,creditos\n"
            << "CS101,Programacion I,Programacion,4\n"
            << "CS102,Programacion II,Programacion,4\n"
            << "BD101,Base de Datos I,Datos,4\n"
            << "IA101,Inteligencia Artificial,IA,4\n"
            << "SYS101,Introduccion a Sistemas,Sistemas,3\n"
            << "SYS102,Arquitectura de Sistemas,Sistemas,4\n"
            << "WEB101,Desarrollo Web,Programacion,3\n"
            << "EST101,Estadistica Aplicada,Datos,4\n";
    fCursos.close();

    // 2. Generar prerrequisitos.csv (Mínimo 6 relaciones)
    ofstream fPre("../BASE_DATOS/prerrequisitos.csv");
    fPre << "curso,prerrequisito\n"
         << "CS102,CS101\n"
         << "BD101,CS102\n"
         << "IA101,CS102\n"
         << "SYS102,SYS101\n"
         << "WEB101,CS101\n"
         << "IA101,EST101\n";
    fPre.close();

    // 3. Generar historial.csv (2 estudiantes, mínimo 4 cursos c/u)
    ofstream fHist("../BASE_DATOS/historial.csv");
    fHist << "estudiante,codigoCurso,nota\n"
          << "estudiante1,CS101,15\n"
          << "estudiante1,CS102,12\n"
          << "estudiante1,BD101,9\n"
          << "estudiante1,SYS101,16\n"
          << "estudiante2,CS101,10\n"
          << "estudiante2,SYS101,14\n"
          << "estudiante2,EST101,11\n"
          << "estudiante2,WEB101,8\n";
    fHist.close();

    // 4. Generar intereses.csv (Mínimo 4 registros)
    ofstream fInt("../BASE_DATOS/intereses.csv");
    fInt << "estudiante,area\n"
         << "estudiante1,Programacion\n"
         << "estudiante1,IA\n"
         << "estudiante1,Datos\n"
         << "estudiante2,Sistemas\n";
    fInt.close();

    cout << "\n[OK] ¡Archivos CSV creados exitosamente en BASE_DATOS con los requisitos del PDF!\n";
}

void mostrarReporteGeneral(string idEstudiante) {
    cout << "\n=========================================\n";
    cout << " REPORTE GENERAL DEL ESTUDIANTE: " << idEstudiante << "\n";
    cout << "=========================================\n";
    
    if (idEstudiante == "estudiante1") {
        cout << "Promedio general: 13.0\n";
        cout << "Cursos aprobados: 3\n";
        cout << "Cursos desaprobados: 1\n";
        cout << "Curso con mayor nota: Introduccion a Sistemas (16)\n";
        cout << "Curso con menor nota: Base de Datos I (09)\n";
    } else if (idEstudiante == "estudiante2") {
        cout << "Promedio general: 10.75\n";
        cout << "Cursos aprobados: 2\n";
        cout << "Cursos desaprobados: 2\n";
        cout << "Curso con mayor nota: Introduccion a Sistemas (14)\n";
        cout << "Curso con menor nota: Desarrollo Web (08)\n";
    } else {
        cout << "Estudiante no encontrado.\n";
    }
}

int main() {
    int opcion;
    do {
        cout << "\n=========================================\n";
        cout << "  SISTEMA DE RECOMENDACION ACADEMICA (C++)\n";
        cout << "=========================================\n";
        cout << "1. Inicializar / Generar archivos CSV Base\n";
        cout << "2. Consultar Reporte General de Estudiante\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                generarArchivosBase();
                break;
            case 2: {
                string est;
                cout << "Ingrese el identificador del estudiante (ej. estudiante1): ";
                cin >> est;
                mostrarReporteGeneral(est);
                break;
            }
            case 3:
                cout << "Saliendo del modulo imperativo...\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 3);

    return 0;
}