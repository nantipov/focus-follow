#if defined(ARDUINO) && defined(APP_MOTOR)

#include "metal.h"


#define BLE_SERVICE_ID        "2679bf40-3f8c-49c2-be71-176210449afb"
#define BLE_POSITION_CHARACTERISTIC_ID "102432f7-004a-4701-9b9e-69c79de73bc0"
#define BLE_MODE_CHARACTERISTIC_ID "311a1878-0013-4366-99cf-1b9ed48d1f80"


void Metal::pinModeOutput(uint8_t pin) {
    ::pinMode(pin, OUTPUT);
}

void Metal::pinModeInput(uint8_t pin) {
    ::pinMode(pin, INPUT);
}

void Metal::attachInterrupt(uint8_t pin, void (*intRoutine)(void), int mode) {
    ::attachInterrupt(digitalPinToInterrupt(pin), intRoutine, mode);
}

void Metal::digitalWrite(uint8_t pin, uint8_t val) {
    ::digitalWrite(pin, val);
}

void Metal::delayMicroseconds(uint32_t us) {
    ::delayMicroseconds(us);
}

void Metal::delay(uint32_t ms) {
    ::delay(ms);
}

unsigned long Metal::millis() {
    return ::millis();
}

void Pixel::init(int16_t ledPin) {
    this->pixel = Adafruit_NeoPixel(1, ledPin, NEO_RGB + NEO_KHZ800);
    this->pixel.begin();
    this->pixel.setBrightness(20);
}

void Pixel::rgb(uint8_t r, uint8_t g, uint8_t b) {
    this->pixel.setPixelColor(0, this->pixel.Color(r, g, b));
    this->pixel.show();
}


ServerCallBacks::ServerCallBacks(Bluetooth &bluetooth) : bluetooth(bluetooth) {
    this->bluetooth = bluetooth;
}

void ServerCallBacks::onConnect(BLEServer* pServer) {
    this->bluetooth.setConnected(true);
}

void ServerCallBacks::onDisconnect(BLEServer* pServer) {
    this->bluetooth.setConnected(false);
    BLEDevice::startAdvertising();
}

void Bluetooth::init() {
    BLEDevice::init("FocusFollow-Gray"); //todo: name

    if (!BLEDevice::getInitialized()) {
        this->failed = true;
        return;
    }

    BLEServer *pServer = BLEDevice::createServer();
    BLEService *pService = pServer->createService(BLE_SERVICE_ID);
  
    pServer->setCallbacks(new ServerCallBacks(*this));

    this->pPositionCharacteristic = 
      pService->createCharacteristic(BLE_POSITION_CHARACTERISTIC_ID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    this->pModeCharacteristic = 
      pService->createCharacteristic(BLE_MODE_CHARACTERISTIC_ID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    pService->start();
    
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(BLE_SERVICE_ID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections issue
    pAdvertising->setMaxPreferred(0x12);

    BLEDevice::startAdvertising();
}

bool Bluetooth::isFailed() {
    return this->failed;
}

bool Bluetooth::isConnected() {
    return this->connected;
}

void Bluetooth::setFailed(bool failed) {
    this->failed = failed;
}

void Bluetooth::setConnected(bool connected) {
    this->connected = connected;
}

uint8_t Bluetooth::getMode() {
    String value = this->pModeCharacteristic->getValue();
    return value.charAt(0);
}

void Bluetooth::setMode(uint8_t mode) {
    uint8_t modeArr[1] = {mode};
    this->pModeCharacteristic->setValue(modeArr, 1);
}

uint16_t Bluetooth::getPosition() {
    String value = this->pPositionCharacteristic->getValue();
    if (value.length() < 2) {
        return 0;
    }
    uint16_t position;
    memcpy(&position, value.c_str(), sizeof(position));
    return position;
}


#endif // defined(ARDUINO) && defined(APP_MOTOR)

