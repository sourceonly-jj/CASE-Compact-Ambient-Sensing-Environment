// ==========================
// OLED screens
// ==========================

void drawMainScreen() {
  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(timeStr);

  display.setTextSize(1);
  display.setCursor(0, 24);
  display.print("Temp: ");
  if (isnan(temperature)) display.println("N/A");
  else {
    display.print(temperature, 1);
    display.println(" C");
  }

  display.print("Hum : ");
  if (isnan(humidity)) display.println("N/A");
  else {
    display.print(humidity, 1);
    display.println(" %");
  }

  display.setCursor(0, 44);
  if (WiFi.status() == WL_CONNECTED) display.println("WiFi OK");
  else display.println("No WiFi");

  display.setCursor(0, 54);
  if (firebaseIdToken.length() > 0) display.println("Firebase auth OK");
  else display.println("Auth pending/fail");

  display.display();
}

void drawTempGraphScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Temp Graph");

  int count = historyFilled ? HISTORY_SIZE : historyIndex;
  if (count < 2) {
    display.setCursor(0, 20);
    display.println("Collecting data...");
    display.display();
    return;
  }

  float minT = 1000, maxT = -1000;
  for (int i = 0; i < count; i++) {
    int idx = historyFilled ? (historyIndex + i) % HISTORY_SIZE : i;
    if (tempHistory[idx] < minT) minT = tempHistory[idx];
    if (tempHistory[idx] > maxT) maxT = tempHistory[idx];
  }

  if (maxT == minT) {
    maxT += 1;
    minT -= 1;
  }

  int left = 18;
  int top = 18;
  int width = 106;
  int height = 36;

  display.drawRect(left, top, width, height, SSD1306_WHITE);

  display.setCursor(0, top - 1);
  display.print((int)maxT);

  display.setCursor(0, top + height - 7);
  display.print((int)minT);

  display.setCursor(left, 57);
  display.print("O");

  display.setCursor(left + width - 6, 57);
  display.print("N");

  for (int i = 0; i < count - 1; i++) {
    int idx1 = historyFilled ? (historyIndex + i) % HISTORY_SIZE : i;
    int idx2 = historyFilled ? (historyIndex + i + 1) % HISTORY_SIZE : (i + 1);

    int x1 = left + (i * (width - 1)) / (count - 1);
    int x2 = left + ((i + 1) * (width - 1)) / (count - 1);

    int y1 = top + height - 1 - (int)(((tempHistory[idx1] - minT) / (maxT - minT)) * (height - 1));
    int y2 = top + height - 1 - (int)(((tempHistory[idx2] - minT) / (maxT - minT)) * (height - 1));

    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }

  display.display();
}

void drawHumGraphScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Hum Graph");

  int count = historyFilled ? HISTORY_SIZE : historyIndex;
  if (count < 2) {
    display.setCursor(0, 20);
    display.println("Collecting data...");
    display.display();
    return;
  }

  float minH = 1000, maxH = -1000;
  for (int i = 0; i < count; i++) {
    int idx = historyFilled ? (historyIndex + i) % HISTORY_SIZE : i;
    if (humHistory[idx] < minH) minH = humHistory[idx];
    if (humHistory[idx] > maxH) maxH = humHistory[idx];
  }

  if (maxH == minH) {
    maxH += 1;
    minH -= 1;
  }

  int left = 18;
  int top = 18;
  int width = 106;
  int height = 36;

  display.drawRect(left, top, width, height, SSD1306_WHITE);

  display.setCursor(0, top - 1);
  display.print((int)maxH);

  display.setCursor(0, top + height - 7);
  display.print((int)minH);

  display.setCursor(left, 57);
  display.print("O");

  display.setCursor(left + width - 6, 57);
  display.print("N");

  for (int i = 0; i < count - 1; i++) {
    int idx1 = historyFilled ? (historyIndex + i) % HISTORY_SIZE : i;
    int idx2 = historyFilled ? (historyIndex + i + 1) % HISTORY_SIZE : (i + 1);

    int x1 = left + (i * (width - 1)) / (count - 1);
    int x2 = left + ((i + 1) * (width - 1)) / (count - 1);

    int y1 = top + height - 1 - (int)(((humHistory[idx1] - minH) / (maxH - minH)) * (height - 1));
    int y2 = top + height - 1 - (int)(((humHistory[idx2] - minH) / (maxH - minH)) * (height - 1));

    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }

  display.display();
}

void drawStatsScreen() {
  display.clearDisplay();
  display.setTextSize(1);

  // Title sits in yellow region
  display.setCursor(0, 0);
  display.println("Stats");

  // Data starts below yellow section
  display.setCursor(0, 18);
  display.print("AvgT: ");
  if (isnan(avgTemperature)) display.println("N/A");
  else {
    display.print(avgTemperature, 1);
    display.println("C");
  }

  display.print("AvgH: ");
  if (isnan(avgHumidity)) display.println("N/A");
  else {
    display.print(avgHumidity, 1);
    display.println("%");
  }

  display.print("Dew : ");
  if (isnan(dewPointC)) display.println("N/A");
  else {
    display.print(dewPointC, 1);
    display.println("C");
  }

  display.setCursor(0, 48);
  display.print("Trend:");
  display.print(tempTrend);

  display.setCursor(0, 56);
  display.print("Up:");
  display.print(millis() / 1000);
  display.print("s");

  display.display();
}
