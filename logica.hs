import System.IO
import Data.List (isPrefixOf)

-- 1. Definición de alias de tipos (Type Synonyms) para mayor claridad
type Estudiante = String
type CursoCodigo = String
type Nota = Int
type RegistroNota = (Estudiante, CursoCodigo, Nota)

-- 2. Función manual para separar las comas del CSV sin depender de librerías externas
splitCSV :: String -> [String]
splitCSV "" = []
splitCSV s = 
    let (conComa, resto) = break (== ',') s
    in conComa : case resto of
                    [] -> []
                    (_:xs) -> splitCSV xs

-- 3. Funciones puras de orden superior (Uso de Filter y Lambda)
obtenerAprobados :: [RegistroNota] -> [RegistroNota]
obtenerAprobados registros = filter (\(_, _, nota) -> nota >= 11) registros

obtenerDesaprobados :: [RegistroNota] -> [RegistroNota]
obtenerDesaprobados registros = filter (\(_, _, nota) -> nota < 11) registros

-- 4. Función de procesamiento numérico y conversión con fromIntegral
calcularPromedio :: [RegistroNota] -> Float
calcularPromedio [] = 0.0
calcularPromedio registros = 
    let suma = sum (map (\(_, _, nota) -> nota) registros)
        total = length registros
    in fromIntegral suma / fromIntegral total

-- 5. Patrones y Guardas para lógica de negocio
clasificarRendimiento :: Float -> String
clasificarRendimiento prom
    | prom >= 16.0 = "Alto"
    | prom >= 13.0 = "Medio"
    | otherwise    = "Bajo"

generarRecomendacion :: String -> String
generarRecomendacion rendimiento
    | rendimiento == "Alto"  = "El estudiante tiene buen rendimiento. Puede llevar cursos de mayor dificultad."
    | rendimiento == "Medio" = "Rendimiento estable. Siga planificando adecuadamente sus cursos."
    | otherwise              = "Se recomienda reforzar cursos base antes de llevar cursos avanzados."

-- 6. Parseador de líneas de texto a tu Tupla estructurada
parsearLineaHistorial :: String -> RegistroNota
parsearLineaHistorial linea = 
    let tokens = splitCSV linea
    in (tokens !! 0, tokens !! 1, read (tokens !! 2) :: Int)

-- 7. Función Principal (Módulo de Entrada/Salida con estructura Do)
main :: IO ()
main = do
    putStrLn "========================================="
    putStrLn "   ANALISIS DE NOTAS (MODULO HASKELL)    "
    putStrLn "========================================="
    
    -- RUTA CORRECTA: Apunta a la carpeta que ordenamos
    contenido <- readFile "BASE_DATOS/historial.csv"
    
    let lineas = lines contenido
        lineasDatos = tail lineas -- Omitimos la cabecera (estudiante,codigoCurso,nota)
        todosLosRegistros = map parsearLineaHistorial lineasDatos
        
        -- Filtramos los datos del estudiante1 para el reporte funcional
        registrosEst1 = filter (\(est, _, _) -> est == "estudiante1") todosLosRegistros

    let promedio = calcularPromedio registrosEst1
        aprobados = obtenerAprobados registrosEst1
        desaprobados = obtenerDesaprobados registrosEst1
        rendimiento = clasificarRendimiento promedio
        recomendacion = generarRecomendacion rendimiento

    -- Impresión de resultados en consola
    putStrLn "Estudiante analizado: estudiante1"
    putStrLn $ "-> Promedio Calculado: " ++ show promedio
    putStrLn $ "-> Cursos Aprobados:   " ++ show (map (\(_, curso, _) -> curso) aprobados)
    putStrLn $ "-> Cursos Desaprobados: " ++ show (map (\(_, curso, _) -> curso) desaprobados)
    putStrLn $ "-> Tipo de Rendimiento: " ++ rendimiento
    putStrLn $ "-> Recomendacion:       " ++ recomendacion
    putStrLn "========================================="