#include <SoftwareSerial.h>
SoftwareSerial nextion(10, 11);
int EncA = 2;
int EncB = 3;
int ZSignal = 4;
int MotorDirection = 5;
int MotorPulse = 6;
int Receiver1 = 7; 
int Receiver2 = 8;
int RelayModule = 9;
int NextionDistance = 2;
int NextionTime = 30;
int MotorStatus = 1; // Adjust for direction of motor rotation
float MotorDelay = 1; // Adjust for motor delay; usually within microseconds ee
const float DistanceX1 = 3.5;
const float DistanceX2 = 6.40;
const float InsHeight = 8;
unsigned long DebounceTime = 120;

static long ImprompCount = 0;
unsigned long LastTime = 0;
bool Home = false;
int lastEncoded = 0;
int ComponentNumber = 0;
int PageNumber = 0;
int Digit1 = 0;
int Digit2 = 0;
int Digit3 = 0;
int Digit4 = 0;
int Flag1 = 0;
int Flag2 = 0;
int Flag3 = 0;
int Flag4 = 0;
int MiscFlag = 0;
int LastFlag = -1;
int Receiver1Index = 0;
int Receiver2Index = 0;
const int Cardinality = 500;
float Average = 0;
float Array[Cardinality];
volatile long RevolutePulse = 0;

float RefractiveIndex = 0;
float ObjectLength = 0;
float ObjectHeight = 0;
float ImprompRev = 0;
float Revolution0 = 0;
float Revolution1 = 0;
float Revolution2 = 0;

float LowerBound[] = {1.480, 1.571, 1.455, 1.486, 1.960, 1.762, 1.733, 1.745, 1.738, 1.712, 1.715, 1.486, 1.636, 1.610, 1.571, 1.544, 1.730, 1.614, 1.627, 1.658, 1.542, 1.564, 1.433, 1.635, 1.691, 1.671, 1.650, 1.660, 1.650, 1.627, 1.540, 1.632, 1.691, 1.700, 1.559, 1.525, 1.843, 1.757, 1.804, 1.787, 1.721, 1.652, 1.612, 1.544, 1.544, 1.762, 1.762, 1.525, 1.675, 1.631, 1.665, 1.719, 1.563, 1.575, 1.997, 1.518, 1.502, 1.660, 1.580, 1.610, 1.603, 2.583, 1.691, 1.338};
float UpperBound[] = {1.563, 1.579, 1.457, 1.658, 2.248, 1.778, 1.768, 1.759, 1.745, 1.736, 1.732, 1.658, 1.648, 1.638, 1.614, 1.553, 1.820, 1.666, 1.650, 1.684, 1.578, 1.602, 1.448, 1.690, 1.700, 1.699, 1.670, 1.681, 1.670, 1.636, 1.579, 1.653, 1.700, 1.723, 1.573, 1.552, 2.110, 1.804, 2.079, 1.816, 1.850, 1.688, 1.644, 1.553, 1.553, 1.778, 1.778, 1.548, 1.704, 1.670, 1.712, 1.732, 1.580, 1.585, 2.093, 1.526, 1.519, 1.699, 1.610, 1.640, 1.651, 2.700, 1.709, 1.362};
String Object[] = {"Acrylic", "Polycarbon", "Polyslc_Gl", "Calcite", "Diamond", "Corundum", "Epidote", "Alexandrit", "Gros_Garnt", "Spinel", "Kyanite", "Onyx", "Barite", "Topaz", "Anhydrite", "Quartz", "Garnet", "Tourmaline", "Andalusite", "Sillimanit", "Iolite", "Beryl", "Fluorite", "Peridot", "Tanzanite", "Diopside", "Enstatite", "Spodumene", "Phenakite", "Danburite", "Scapolite", "Apatite", "Zoisite", "Idocrase", "Labradorit", "Sunstone", "Sphene", "Benitoite", "Cerussite", "Painite", "Smithsonit", "Jadeite", "Lazulite", "Amethyst", "Citrine", "Ruby", "Sapphire", "Emerald", "Axinite", "Clinohumit", "Sinhalite", "Taaffeite", "Bytownite", "Anorthite", "Cassiterit", "Ortho_Feld", "Petalite", "Kornerupin", "Ekanite", "Uvite", "Lidicotite", "Brookite", "Willemite", "Cryolite"};
String Result;
int MappingSet1[] = {2, 9, 10, 11, 12, 13, 14, 15, 16, 17, 19, 18, 1, 3, 8};
int MappingSet2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0, -1, -2, -3, -3, -3};

void setup() {
  nextion.begin(9600);
  Serial.begin(9600);
  pinMode(EncA, INPUT_PULLUP);
  pinMode(EncB, INPUT_PULLUP);
  pinMode(ZSignal, INPUT);

  pinMode(MotorDirection, OUTPUT);
  pinMode(MotorPulse, OUTPUT);
  pinMode(Receiver1, INPUT);
  pinMode(Receiver2, INPUT);
  pinMode(RelayModule, OUTPUT);

  digitalWrite(RelayModule, LOW);

  attachInterrupt(digitalPinToInterrupt(EncA), InterruptFunc, CHANGE);
  attachInterrupt(digitalPinToInterrupt(EncB), InterruptFunc, CHANGE);


  Func("page page0");

  PageNumber = 0;
  delay(300);
}

void loop() {
  if (PageNumber == 0){
    if (ButtonDetector(0, 4, 0) == true){
      Func("page page1");
      PageNumber = 1;
    }
  } else if (PageNumber == 1 && Flag4 == 0){
    if (Flag3 == 0){
      Flag1 = 0;
      Func("t0.txt=\"Object Length\"");
      String Array[] = {"n4", "n5", "n6", "n7"};
      for (int i = 0; i < 4; i++){
      Func(Array[i] + ".val=0");
      Flag4 = 1;
      }
    } else if (Flag3 == 1){
      Flag1 = 0;
      Func("t0.txt=\"Object Height\"");
      String Array[] = {"n4", "n5", "n6", "n7"};
      for (int i = 0; i < 4; i++){
      Func(Array[i] + ".val=0");
      Flag4 = 1;
      }
      }
    } else if (PageNumber == 1 && Flag4 == 1){
      NumPad();
    } else if (PageNumber == 2){
      MotorMain();
    } else if (PageNumber == 3){

      if (MiscFlag == 2){
      MiscFlag = 3;
      String Index1 = String(ObjectLength, 3);
      String Index2 = String(ObjectHeight, 3);
      String Index3 = String(RefractiveIndex, 3);
      String Index4 = String(fabs(fmod(Revolution0 - Revolution1, 360)), 2);
      Extrapol();

      Serial.print("Revolution0 : " + String(Revolution0, 3) + "\n");
      Serial.print("Revolution1 : " + String(Revolution1, 3) + "\n");
      Serial.print("Revolution2 : " + String(Revolution2, 3) + "\n");
      Func("t6.txt=\"" + Index4 + "\"");
      Func("t7.txt=\"" + Index3 + "\"");
      Func("t8.txt=\"" + Index2 + "\"");
      Func("t9.txt=\"" + Index1 + "\""); 
      }
      
      if (ButtonDetector(3, 11, 0) == true){
       PageNumber = 4;
       Func("page Result");
      }
    } else if (PageNumber == 4){
      Func("g0.txt=\"" + Result + "\"");
      Func("g0.dis=" + String(NextionDistance));
      Func("g0.tim=" + String(NextionTime));
      delay(50000);
      PageNumber = 6;
      Func("page page6");
    } else if (PageNumber == 6){
      delay(10000);
      Home = false;
      Receiver1Index = 0;
      Receiver2Index = 0;
      PageNumber = 0;
      Digit1 = 0;
      Digit2 = 0;
      Digit3 = 0;
      Digit4 = 0;
      Flag1 = 0;
      Flag2 = 0;
      Flag3 = 0;
      Flag4 = 0;
      LastFlag = -1;
      MiscFlag = 0;
      LastTime = 0;
      lastEncoded = 0;
      ComponentNumber = 0;
      Func("page page0");
    }
  }


void Func(String a) { // Checked
  nextion.print(a);
  nextion.write(0xFF); nextion.write(0xFF); nextion.write(0xFF);
}

bool ButtonDetector(int Page, int Comp, int Eve){
  if (nextion.available() >= 7 && nextion.read() == 0x65){
    byte PageID = nextion.read();
    byte ComponentID = nextion.read();
    byte EventID = nextion.read();
    nextion.read(); nextion.read(); nextion.read();

    if (PageID == Page && ComponentID == Comp && EventID == Eve && millis() - LastTime >= DebounceTime){
      LastTime = millis();
      return true;
    }
  }return false;
}

void CompReturn(int Page) {
  if (nextion.available() >= 7 && nextion.read() == 0x65) {
    byte PageID = nextion.read();
    byte ComponentID = nextion.read();
    byte EventID = nextion.read();
    nextion.read(); nextion.read(); nextion.read();

    if (PageID == Page && EventID == 0 && millis() - LastTime >= DebounceTime) {
      LastTime = millis();
      if (ComponentID == 19 && Flag1 > 0) {
        Flag1--;
        Flag2 = 1;
      } else if (ComponentID == 18 && Flag1 < 3) {
        Flag1++;
        Flag2 = 1;
      } else if (ComponentID != 19 && ComponentID != 18) {
        ComponentNumber = ComponentID;
        Flag2 = 0;
      } else if (ComponentID == 18 && Flag1 == 3 && Flag3 == 0) {
        String Trivial1 = String(Digit1) + String(Digit2) + String(Digit3) + String(Digit4);
        ObjectLength = atof(Trivial1.c_str())/1000;
        Flag3 = 1;
        Flag2 = 1;
        Flag4 = 0;
      } else if (ComponentID == 18 && Flag1 == 3 && Flag3 == 1) {
        String Trivial2 = String(Digit1) + String(Digit2) + String(Digit3) + String(Digit4);
        ObjectHeight = atof(Trivial2.c_str())/1000;
        PageNumber = 2;
        Func("page page3");
        digitalWrite(RelayModule, HIGH);
      }
    }
  }
}

int MappingFunction(int Set1) {
  int len = sizeof(MappingSet1) / sizeof(MappingSet1[0]);
  for (int i = 0; i < len; i++) {
    if (Set1 == MappingSet1[i]) {
      return MappingSet2[i];
    }
  }
  return 0;
}

void NumPad(){
  CompReturn(1);

  if (Flag1 != LastFlag) {
    String prefix[] = {"n4", "n5", "n6", "n7"};
    String piccSet[] = {"n4.picc=9", "n5.picc=10", "n6.picc=11", "n7.picc=12"};
    for (int i = 0; i < 4; i++) {
      Func((Flag1 == i) ? piccSet[i] : prefix[i] + ".picc=3");
    }
    LastFlag = Flag1;
  }

  if (Flag2 == 0) {
    int digit = MappingFunction(ComponentNumber);
    if (Flag1 == 0 && digit != -3 && Digit1 != digit) {
      Digit1 = digit;
      Func("n4.val=" + String(Digit1));
    } else if (Flag1 == 1 && digit != -3 && Digit2 != digit) {
      Digit2 = digit;
      Func("n5.val=" + String(Digit2));
    } else if (Flag1 == 2 && digit != -3 && Digit3 != digit){
      Digit3 = digit;
      Func("n6.val=" + String(Digit3));
    } else if (Flag1 == 3 && digit != -3 && Digit4 != digit){
      Digit4 = digit;
      Func("n7.val=" + String(Digit4));
    }
  }
}

void InterruptFunc() { // Checked
  int MSB = digitalRead(EncA);
  int LSB = digitalRead(EncB);

  int encoded = (MSB << 1) | LSB;
  int sum  = (lastEncoded << 2) | encoded;

  if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011)
    RevolutePulse++;
  else if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000)
    RevolutePulse--;

  lastEncoded = encoded;
}

float ImpromRevCount(){ // Checked
  noInterrupts();
  ImprompCount = RevolutePulse%8000;
  interrupts();

  while (ImprompCount < 0){
    ImprompCount = ImprompCount + 8000;
  }

  ImprompRev = (fmod(ImprompCount, 8000.00000000))*(360.00000000/8000.00000000);
  return ImprompRev;
}

void MotorMain(){

  digitalWrite(MotorDirection, (MotorStatus == 1) ? HIGH : LOW);

  while (Home == false){
    digitalWrite(MotorPulse, HIGH);
    if (CheckZ()) return;
    delay(MotorDelay);
    if (CheckZ()) return;
    digitalWrite(MotorPulse, LOW);
    if (CheckZ()) return;
    delay(MotorDelay);
    if (CheckZ()) return;
  }

  if (Home == true && MiscFlag == 0){
      //digitalWrite(RelayModule, LOW);
            noInterrupts();
      RevolutePulse = 4000;
      interrupts();

      delay(500);
      for (int i = 0; i < Cardinality; i ++){
            Array[i] = ImpromRevCount();
            delay(10);
          }
          Average = 0;
      for (int i = 0; i < Cardinality; i ++){
            Average += Array[i];
          }
          Revolution0 = Average/Cardinality;
      //digitalWrite(RelayModule, HIGH);
      digitalWrite(MotorDirection, (MotorStatus == 1) ? LOW : HIGH);

    while (Receiver2Index == 0){
      if (digitalRead(Receiver1) == 0 && MiscFlag == 0){
        //digitalWrite(RelayModule, LOW);
        MiscFlag = 1;
        delay(500);
        for (int i = 0; i < Cardinality; i ++){
            Array[i] = ImpromRevCount();
            delay(10);
          }
          Average = 0;
        for (int i = 0; i < Cardinality; i ++){
            Average += Array[i];
          }
          Revolution1 = (Average/Cardinality); //ปรับ Offsets
          Receiver2Index = 1;
          digitalWrite(RelayModule, HIGH);
        } else if (digitalRead(Receiver2) == 0 && MiscFlag == 1){
        delay(500);
        for (int i = 0; i < Cardinality; i ++){
            Array[i] = ImpromRevCount();
            delay(10);
          }
          Average = 0;
        for (int i = 0; i < Cardinality; i ++){
            Average += Array[i];
          }
          Revolution2 = Average/Cardinality;
      }
        digitalWrite(MotorPulse, HIGH);
        delay(MotorDelay); 
        digitalWrite(MotorPulse, LOW); 
        delay(MotorDelay);
    }
  } else if (Home == true && MiscFlag == 1 && Receiver2Index == 1){
      MiscFlag = 2;
              digitalWrite(RelayModule, LOW);
        float k1 = (DistanceX1 + (ObjectHeight - InsHeight)*tan((Revolution1 - Revolution0)*2*(3.1415926535897932384626)/360))/ObjectHeight;
        float k2 = (DistanceX2 + (ObjectHeight - InsHeight)*tan(fabs(fmod(Revolution2 - Revolution0, 360))))/ObjectHeight;

        Serial.print(k1, 3);
        RefractiveIndex = (sin((Revolution1 - Revolution0)*2*(3.1415926535897932384626)/360)*sqrt((k1*k1) + 1))/k1;
        //RefractiveIndex = ((sin(fabs(fmod(Revolution0 - Revolution1, 360)))*sqrt((k1*k1) + 1))/k1 + (sin(fabs(fmod(Revolution0 - Revolution2, 360)))*sqrt((k2*k2) + 1))/k2)/2;
        PageNumber = 3;
        Func("page page4");
  }
}

bool CheckZ() { // Checked
  if (digitalRead(ZSignal) == HIGH) {
    Home = true;
    return true;
  } return false;
}

void Extrapol(){
    for (int i = 0; i < 64; i++){
    if (RefractiveIndex > LowerBound[i] && RefractiveIndex < UpperBound[i]){
      Result = Object[i] + " : " + String(LowerBound[i], 3) + " - " + String(UpperBound[i], 3) + "\r\n" + Result;
    }
  }
}