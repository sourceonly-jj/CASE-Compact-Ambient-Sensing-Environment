// ==========================
// Sensor
// ==========================

void readSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
    addToHistory(t, h);
    lastSuccessfulReadMillis = millis();
    updateDerivedData();
  } else {
    sensorErrorCount++;
    Serial.println("DHT read failed");
  }

  if (!getTimeString(timeStr, sizeof(timeStr))) {
    strcpy(timeStr, "--:--:--");
  }

  Serial.printf(
    "Time: %s | T: %.1fC | H: %.1f%% | AvgT: %.1f | AvgH: %.1f | Dew: %.1f\n",
    timeStr, temperature, humidity, avgTemperature, avgHumidity, dewPointC
  );
}
