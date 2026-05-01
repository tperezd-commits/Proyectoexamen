#define NOMINMAX 
#include <iostream>
#include <windows.h>
#include <sqlext.h>
#include <string>
#include <limits> 

#pragma comment(lib, "odbc32.lib")

using namespace std;

// --- PROTOTIPOS ---
void mostrarError(SQLSMALLINT tipoHandle, SQLHANDLE handle);
bool existeID(SQLHDBC hDbc, string tabla, int id); // Nueva función auxiliar

void menuAlumnos(SQLHDBC hDbc);
void insertarAlumno(SQLHDBC hDbc);
void listarAlumnosMaestro(SQLHDBC hDbc);
void modificarAlumno(SQLHDBC hDbc);
void eliminarAlumno(SQLHDBC hDbc);

void menuCursos(SQLHDBC hDbc);
void insertarCurso(SQLHDBC hDbc);
void listarCursos(SQLHDBC hDbc);
void modificarCurso(SQLHDBC hDbc);
void eliminarCurso(SQLHDBC hDbc);

void menuSecciones(SQLHDBC hDbc);
void insertarSeccion(SQLHDBC hDbc);
void listarSecciones(SQLHDBC hDbc);
void modificarSeccion(SQLHDBC hDbc);
void eliminarSeccion(SQLHDBC hDbc);

void asignarAlumnoCurso(SQLHDBC hDbc);
void asignarAlumnoSeccion(SQLHDBC hDbc);

// --- UTILITARIOS ---
int leerEntero() {
    int n;
    while (!(cin >> n)) {
        cout << "[!] Entrada invalida. Por favor, ingrese un numero: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return n;
}

// Función para verificar si un registro existe antes de operar
bool existeID(SQLHDBC hDbc, string tabla, int id) {
    SQLHSTMT hS;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    string q = "SELECT id FROM " + tabla + " WHERE id = " + to_string(id);
    SQLRETURN ret = SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS);
    bool existe = (ret == SQL_SUCCESS && SQLFetch(hS) == SQL_SUCCESS);
    SQLFreeHandle(SQL_HANDLE_STMT, hS);
    return existe;
}

// --- CONEXIÓN ---
SQLHDBC conectar() {
    SQLHENV hEnv;
    SQLHDBC hDbc;
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLCHAR connStr[] = "DRIVER={MySQL ODBC 9.7 Unicode Driver};SERVER=127.0.0.1;DATABASE=universidadE;UID=root;PWD=Soccer2006**;PORT=3306;OPTION=3;";
    SQLRETURN ret = SQLDriverConnectA(hDbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
    return (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) ? hDbc : NULL;
}

int main() {
    SQLHDBC hDbc = conectar();
    if (hDbc == NULL) {
        cout << "[X] Error critico: No se pudo conectar a la base de datos." << endl;
        system("pause");
        return 1;
    }

    int opcion;
    do {
        system("cls");
        cout << "==== SISTEMA UNIVERSITARIO ====" << endl;
        cout << "1. Alumnos " << endl;
        cout << "2. Cursos " << endl;
        cout << "3. Secciones " << endl;
        cout << "4. Asignar Alumno a Curso" << endl;
        cout << "5. Asignar Alumno a Seccion" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione una opcion: ";
        opcion = leerEntero();

        switch (opcion) {
        case 1: menuAlumnos(hDbc); break;
        case 2: menuCursos(hDbc); break;
        case 3: menuSecciones(hDbc); break;
        case 4: asignarAlumnoCurso(hDbc); break;
        case 5: asignarAlumnoSeccion(hDbc); break;
        }
    } while (opcion != 6);

    SQLDisconnect(hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    return 0;
}

// --- MÓDULO ALUMNOS ---
void menuAlumnos(SQLHDBC hDbc) {
    int op;
    do {
        system("cls");
        cout << "--- MODULO ALUMNOS ---\n1. Listar\n2. Grabar Nuevo\n3. Modificar\n4. Eliminar\n5. Regresar\nOpcion: ";
        op = leerEntero();
        switch (op) {
        case 1: listarAlumnosMaestro(hDbc); break;
        case 2: insertarAlumno(hDbc); break;
        case 3: modificarAlumno(hDbc); break;
        case 4: eliminarAlumno(hDbc); break;
        }
    } while (op != 5);
}

void listarAlumnosMaestro(SQLHDBC hDbc) {
    system("cls");
    cout << "--- REPORTE MAESTRO DE ALUMNOS ---" << endl;
    cout << "ID\tCARNET\t\tNOMBRE COMPLETO\t\tCURSO\t\tSECCION" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    SQLHSTMT hStmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    string query = "SELECT a.id, a.carnet, a.nombres, a.apellidos, IFNULL(c.nombre, 'Sin curso'), IFNULL(s.nombre, 'Sin seccion') "
        "FROM alumnos a LEFT JOIN alumno_curso ac ON a.id = ac.id_alumno LEFT JOIN cursos c ON ac.id_curso = c.id "
        "LEFT JOIN alumno_seccion ase ON a.id = ase.id_alumno LEFT JOIN secciones s ON ase.id_seccion = s.id";

    if (SQLExecDirectA(hStmt, (SQLCHAR*)query.c_str(), SQL_NTS) == SQL_SUCCESS) {
        SQLINTEGER id; SQLCHAR car[20], nom[100], ape[100], cur[100], sec[100];
        while (SQLFetch(hStmt) == SQL_SUCCESS) {
            SQLGetData(hStmt, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(hStmt, 2, SQL_C_CHAR, car, 20, NULL);
            SQLGetData(hStmt, 3, SQL_C_CHAR, nom, 100, NULL);
            SQLGetData(hStmt, 4, SQL_C_CHAR, ape, 100, NULL);
            SQLGetData(hStmt, 5, SQL_C_CHAR, cur, 100, NULL);
            SQLGetData(hStmt, 6, SQL_C_CHAR, sec, 100, NULL);
            cout << id << "\t" << car << "\t" << nom << " " << ape << "\t" << cur << "\t" << sec << endl;
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt); system("pause");
}

void insertarAlumno(SQLHDBC hDbc) {
    string n, a, c; cin.ignore();
    cout << "Nombres: "; getline(cin, n); cout << "Apellidos: "; getline(cin, a); cout << "Carnet: "; getline(cin, c);
    SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    string q = "INSERT INTO alumnos (nombres, apellidos, carnet) VALUES ('" + n + "','" + a + "','" + c + "')";
    if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Alumno registrado." << endl;
    SQLFreeHandle(SQL_HANDLE_STMT, hS); system("pause");
}

void modificarAlumno(SQLHDBC hDbc) {
    cout << "ID del alumno a modificar: "; int id = leerEntero();
    if (!existeID(hDbc, "alumnos", id)) {
        cout << "[X] Error: El ID " << id << " no existe." << endl;
    }
    else {
        string n, a; cin.ignore();
        cout << "Nuevos Nombres: "; getline(cin, n);
        cout << "Nuevos Apellidos: "; getline(cin, a);
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "UPDATE alumnos SET nombres='" + n + "', apellidos='" + a + "' WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Actualizado." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

void eliminarAlumno(SQLHDBC hDbc) {
    cout << "ID del alumno a eliminar: "; int id = leerEntero();
    if (!existeID(hDbc, "alumnos", id)) {
        cout << "[X] Error: ID inexistente." << endl;
    }
    else {
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "DELETE FROM alumnos WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Eliminado." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

// --- MÓDULO CURSOS ---
void menuCursos(SQLHDBC hDbc) {
    int op;
    do {
        system("cls");
        cout << "--- MODULO CURSOS ---\n1. Listar\n2. Grabar\n3. Modificar\n4. Eliminar\n5. Regresar\nOpcion: ";
        op = leerEntero();
        switch (op) {
        case 1: listarCursos(hDbc); break;
        case 2: insertarCurso(hDbc); break;
        case 3: modificarCurso(hDbc); break;
        case 4: eliminarCurso(hDbc); break;
        }
    } while (op != 5);
}

void listarCursos(SQLHDBC hDbc) {
    system("cls");
    cout << "--- LISTA DE CURSOS ---\nID\tCODIGO\t\tNOMBRE\n---------------------------------------" << endl;
    SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    if (SQLExecDirectA(hS, (SQLCHAR*)"SELECT id, nombre, codigo FROM cursos", SQL_NTS) == SQL_SUCCESS) {
        SQLINTEGER id; SQLCHAR nom[100], cod[20];
        while (SQLFetch(hS) == SQL_SUCCESS) {
            SQLGetData(hS, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(hS, 2, SQL_C_CHAR, nom, 100, NULL);
            SQLGetData(hS, 3, SQL_C_CHAR, cod, 20, NULL);
            cout << id << "\t" << cod << "\t\t" << nom << endl;
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hS); system("pause");
}

void insertarCurso(SQLHDBC hDbc) {
    string n, c; cin.ignore(); cout << "Nombre: "; getline(cin, n); cout << "Codigo: "; getline(cin, c);
    SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    string q = "INSERT INTO cursos (nombre, codigo) VALUES ('" + n + "','" + c + "')";
    if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Curso creado." << endl;
    SQLFreeHandle(SQL_HANDLE_STMT, hS); system("pause");
}

void modificarCurso(SQLHDBC hDbc) {
    cout << "ID del curso a modificar: "; int id = leerEntero();
    if (!existeID(hDbc, "cursos", id)) {
        cout << "[X] Error: ID no encontrado." << endl;
    }
    else {
        string n, c; cin.ignore();
        cout << "Nuevo Nombre: "; getline(cin, n);
        cout << "Nuevo Codigo: "; getline(cin, c);
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "UPDATE cursos SET nombre='" + n + "', codigo='" + c + "' WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Curso actualizado." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

void eliminarCurso(SQLHDBC hDbc) {
    cout << "ID del curso a eliminar: "; int id = leerEntero();
    if (!existeID(hDbc, "cursos", id)) {
        cout << "[X] Error: ID no existe." << endl;
    }
    else {
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "DELETE FROM cursos WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Curso eliminado." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

// --- MÓDULO SECCIONES ---
void menuSecciones(SQLHDBC hDbc) {
    int op;
    do {
        system("cls");
        cout << "--- MODULO SECCIONES ---\n1. Listar\n2. Grabar\n3. Modificar\n4. Eliminar\n5. Regresar\nOpcion: ";
        op = leerEntero();
        switch (op) {
        case 1: listarSecciones(hDbc); break;
        case 2: insertarSeccion(hDbc); break;
        case 3: modificarSeccion(hDbc); break;
        case 4: eliminarSeccion(hDbc); break;
        }
    } while (op != 5);
}

void listarSecciones(SQLHDBC hDbc) {
    system("cls");
    cout << "--- LISTA DE SECCIONES ---\nID\tSECCION\t\tJORNADA\n---------------------------------------" << endl;
    SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    if (SQLExecDirectA(hS, (SQLCHAR*)"SELECT id, nombre, jornada FROM secciones", SQL_NTS) == SQL_SUCCESS) {
        SQLINTEGER id; SQLCHAR nom[50], jor[50];
        while (SQLFetch(hS) == SQL_SUCCESS) {
            SQLGetData(hS, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(hS, 2, SQL_C_CHAR, nom, 50, NULL);
            SQLGetData(hS, 3, SQL_C_CHAR, jor, 50, NULL);
            cout << id << "\t" << nom << "\t\t" << jor << endl;
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hS); system("pause");
}

void insertarSeccion(SQLHDBC hDbc) {
    string n, j; cin.ignore(); cout << "Nombre: "; getline(cin, n); cout << "Jornada: "; getline(cin, j);
    SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
    string q = "INSERT INTO secciones (nombre, jornada) VALUES ('" + n + "','" + j + "')";
    if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Seccion grabada." << endl;
    SQLFreeHandle(SQL_HANDLE_STMT, hS); system("pause");
}

void modificarSeccion(SQLHDBC hDbc) {
    cout << "ID de seccion a modificar: "; int id = leerEntero();
    if (!existeID(hDbc, "secciones", id)) {
        cout << "[X] Error: ID no encontrado." << endl;
    }
    else {
        string n, j; cin.ignore();
        cout << "Nuevo Nombre: "; getline(cin, n);
        cout << "Nueva Jornada: "; getline(cin, j);
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "UPDATE secciones SET nombre='" + n + "', jornada='" + j + "' WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Actualizada." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

void eliminarSeccion(SQLHDBC hDbc) {
    cout << "ID de seccion a eliminar: "; int id = leerEntero();
    if (!existeID(hDbc, "secciones", id)) {
        cout << "[X] Error: ID inexistente." << endl;
    }
    else {
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "DELETE FROM secciones WHERE id=" + to_string(id);
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Seccion eliminada." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

// --- ASIGNACIONES ---
void asignarAlumnoCurso(SQLHDBC hDbc) {
    system("cls"); cout << "--- ASIGNAR ALUMNO A CURSO ---" << endl;
    cout << "ID del Alumno: "; int a = leerEntero();
    cout << "ID del Curso: "; int c = leerEntero();
    if (!existeID(hDbc, "alumnos", a) || !existeID(hDbc, "cursos", c)) {
        cout << "[X] Error: Verifique que ambos IDs existan." << endl;
    }
    else {
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "INSERT INTO alumno_curso (id_alumno, id_curso) VALUES (" + to_string(a) + "," + to_string(c) + ")";
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Asignado con exito." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

void asignarAlumnoSeccion(SQLHDBC hDbc) {
    system("cls"); cout << "--- ASIGNAR ALUMNO A SECCION ---" << endl;
    cout << "ID del Alumno: "; int a = leerEntero();
    cout << "ID de la Seccion: "; int s = leerEntero();
    if (!existeID(hDbc, "alumnos", a) || !existeID(hDbc, "secciones", s)) {
        cout << "[X] Error: Verifique IDs." << endl;
    }
    else {
        SQLHSTMT hS; SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hS);
        string q = "INSERT INTO alumno_seccion (id_alumno, id_seccion) VALUES (" + to_string(a) + "," + to_string(s) + ")";
        if (SQLExecDirectA(hS, (SQLCHAR*)q.c_str(), SQL_NTS) == SQL_SUCCESS) cout << "[!] Asignado con exito." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hS);
    }
    system("pause");
}

void mostrarError(SQLSMALLINT t, SQLHANDLE h) {
    SQLCHAR s[6], m[256];
    if (SQLGetDiagRecA(t, h, 1, s, NULL, m, sizeof(m), NULL) == SQL_SUCCESS) {
        cout << "[X] Error SQL detectado: " << m << endl;
    }
}