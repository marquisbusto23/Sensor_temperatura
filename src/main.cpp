#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ==========================
// CONFIGURACION
// ==========================

// Correccion manual de temperatura
// Ajusta segun compares con un termometro real
float offsetTemperatura = -2.0;

// Tiempo entre lecturas (20 segundos)
const unsigned long intervaloLectura = 20000;

// Cantidad de lecturas por minuto
const int lecturasPorPromedio = 3;

// Factor de suavizado exponencial
// 0.0 = muy suave
// 1.0 = sin filtro
float alpha = 0.3;

// ==========================
// VARIABLES
// ==========================

unsigned long ultimoTiempo = 0;

float sumaTemperatura = 0;
float sumaHumedad = 0;

int contadorLecturas = 0;

// Valores filtrados
float temperaturaFiltrada = 0;
float humedadFiltrada = 0;

// Primera lectura
bool primeraLectura = true;

void setup()
{
    Serial.begin(9600);

    dht.begin();

    delay(2000);

    Serial.println();
    Serial.println("=== TERMOMETRO DHT11 ===");
    Serial.println("Iniciando lecturas...");
}

void loop()
{
    unsigned long ahora = millis();

    // Espera 20 segundos entre lecturas
    if (ahora - ultimoTiempo >= intervaloLectura)
    {
        ultimoTiempo = ahora;

        float temperatura = dht.readTemperature();
        float humedad = dht.readHumidity();

        // Verifica errores
        if (isnan(temperatura) || isnan(humedad))
        {
            Serial.println("Error leyendo DHT11");
            return;
        }

        // Aplicar calibracion manual
        temperatura += offsetTemperatura;

        // Acumular lecturas
        sumaTemperatura += temperatura;
        sumaHumedad += humedad;

        contadorLecturas++;

        Serial.print("Lectura ");
        Serial.print(contadorLecturas);
        Serial.print("/");
        Serial.println(lecturasPorPromedio);

        // Cuando junta 3 lecturas
        if (contadorLecturas >= lecturasPorPromedio)
        {
            // Promedio
            float promedioTemp =
                sumaTemperatura / lecturasPorPromedio;

            float promedioHum =
                sumaHumedad / lecturasPorPromedio;

            // Primer valor
            if (primeraLectura)
            {
                temperaturaFiltrada = promedioTemp;
                humedadFiltrada = promedioHum;

                primeraLectura = false;
            }
            else
            {
                // Filtro exponencial
                temperaturaFiltrada =
                    alpha * promedioTemp +
                    (1 - alpha) * temperaturaFiltrada;

                humedadFiltrada =
                    alpha * promedioHum +
                    (1 - alpha) * humedadFiltrada;
            }

            // Mostrar resultado final
            Serial.println();
            Serial.println("===== PROMEDIO 1 MINUTO =====");

            Serial.print("Temperatura: ");
            Serial.print(temperaturaFiltrada, 1);
            Serial.println(" C");

            Serial.print("Humedad: ");
            Serial.print(humedadFiltrada, 1);
            Serial.println(" %");

            Serial.println("=============================");
            Serial.println();

            // Reiniciar acumuladores
            sumaTemperatura = 0;
            sumaHumedad = 0;
            contadorLecturas = 0;
        }
    }
}