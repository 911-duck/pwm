
void writePWM(int pin, int pwm, int frq) {
  float s = (1.0 / (float)frq )*1000;   // frq = 1 / time (c)
  float stage = (float)pwm/255;  // pwm -> 0-100% 

  digitalWrite(pin, HIGH);
  delay(s * (stage));

  digitalWrite(pin, LOW);
  delay(s * (1 - stage));
}

int getFRQ(String input){
  if(input.indexOf("frq:") != -1){
    return input.substring(input.indexOf("frq: ")+5, input.indexOf("frq: ")+10).toInt();
  }else{
    return -1;
  }
}

int getPWM(String input){
  if(input.indexOf("pwm:") != -1){
    return input.substring(input.indexOf("pwm: ")+5, input.indexOf("pwm: ")+10).toInt();
  }else{
    return -1;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(13,OUTPUT);
}

int frq = 500;
int pwm = 100;

void loop() {
  writePWM(13, pwm, frq);
  

  if(Serial.available()){
    String input = Serial.readString();

    frq = getFRQ(input) == -1? frq : getFRQ(input);
    pwm = getPWM(input) == -1? pwm : getPWM(input);

    Serial.println(String(frq)+" "+ String(pwm));
  }
}
