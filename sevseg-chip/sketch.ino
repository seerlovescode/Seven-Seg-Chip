void setup() {
  Serial.begin(115200);
}

int i = 0;

void loop() {
  Serial.print(i, HEX);
  i++;
  if (i > 0xf) {
    i = 0;
  }
  delay(500); //  speeds up simulation
}
