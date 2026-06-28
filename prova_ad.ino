#include <OPAMP.h>

uint16_t adc_reading = 0;
uint16_t temp = 0;

// Configurazione Filtro Media Mobile (Finestra: 16 campioni)
const uint8_t NUM_CAMPIONI = 2; 
uint16_t letture[NUM_CAMPIONI];    // Array per salvare le ultime 16 letture
uint8_t indice_lettura = 0;        // Indice del campione corrente nel buffer circolare
uint32_t somma_filtro = 0;         // Mantiene la somma corrente dei 16 campioni
uint16_t media_filtrata = 0;       // Risultato del filtro

// Variabili per il controllo preciso del tempo (Sampling Rate)
unsigned long microsecondi_precedenti = 0;
const unsigned long intervallo_campionamento = 100; // 100 microsecondi = 10 kHz

void setup() 
{
  Serial.begin(115200); 
  OPAMP.begin(OPAMP_SPEED_HIGHSPEED); 
  analogReadResolution(12);
  analogWriteResolution(12);
  
  
  for (uint8_t i = 0; i < NUM_CAMPIONI; i++) {
    letture[i] = 0;
  }
  
  // unsigned long start = millis();
  // while (!Serial && (millis() - start < 3000)); 
}

void loop() 
{
  unsigned long microsecondi_attuali = micros();

  if (microsecondi_attuali - microsecondi_precedenti >= intervallo_campionamento) 
  {
    microsecondi_precedenti = microsecondi_attuali;

    
    adc_reading = analogRead(A5);

    
    // Sottrae il valore più vecchio (quello che sta per essere sovrascritto) dalla somma totale
    somma_filtro -= letture[indice_lettura]; 
    // Legge il nuovo valore e lo salva nel buffer
    letture[indice_lettura] = adc_reading; 
    // Aggiunge il nuovo valore alla somma totale
    somma_filtro += letture[indice_lettura]; 
    // Avanza l'indice nel buffer circolare
    indice_lettura++; 
    
    // Se l'indice raggiunge 16, si azzera grazie alla logica del buffer circolare
    if (indice_lettura >= NUM_CAMPIONI) {
      indice_lettura = 0;
    }

    // Calcola la media: dividere per 16 equivale a scalare a destra di 4 bit (>> 4)
    // Questo è infinitamente più veloce di una divisione standard '/'
    media_filtrata = (somma_filtro >> 1); 

    // 3. Elaborazione sul dato filtrato
    // temp = media_filtrata;
    // temp = ((temp - 2048) * 2) + 2048; 
    // media_filtrata = temp;

    // 4. Output analogico e seriale
    analogWrite(A0, media_filtrata);
    //Serial.println(media_filtrata); 
  }
}
