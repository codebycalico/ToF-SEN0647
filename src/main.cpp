/*
 * How Fast testing TOF
 * References: https://cdn-learn.adafruit.com/assets/assets/000/110/623/original/adafruit_products_Adafruit_ItsyBitsy_M0_pinout.png?1649362886
 * https://wiki.dfrobot.com/SKU_SEN0647_TOF_laser_ranging_sensor_25m#target_4
 * https://www.digikey.com/en/products/detail/dfrobot/SEN0647/27526971
 * https://www.dfrobot.com/product-2921.html?srsltid=AfmBOoqskE2FtzfhmlygvSdU_PQ_8sYrAMtkjHdQpz-mtv6iKmeJHDVV
 */

#include <Arduino.h>
#include <Wire.h> //I2C library

#define deviceaddress 0x08

typedef struct
{
  uint8_t id;               // ID
  uint8_t interface_mode;   // Communication interface mode, 0-UART, 1-CAN, 2-I/O, 3-IIC
  uint32_t uart_baudrate;   // UART baud rate
  uint32_t system_time;     // System time
  float dis;                // Distance
  uint16_t dis_status;      // Distance status indication
  uint16_t signal_strength; // Signal strength
  uint8_t range_precision;  // Ranging accuracy
} tof_parameter;            // Parameters output by TOFSense-F

tof_parameter tof0; // Define a structure to store the decoded data

uint8_t DATA[4] = {0};

uint8_t bbt[4] = {0x00, 0xc2, 0x01, 0x00};

void i2c_writeN(uint8_t registerAddress, uint8_t *buf, size_t len)
{

  Wire.beginTransmission(deviceaddress);
  Wire.write(registerAddress); // MSB
  Wire.write(buf, len);
  Wire.endTransmission();
  // delay(4);
}

int16_t i2c_readN(uint8_t registerAddress, uint8_t *buf, size_t len)
{
  uint8_t i = 0;
  Wire.beginTransmission(deviceaddress);
  Wire.write(registerAddress);
  if (Wire.endTransmission(false) != 0)
  {
    return -1;
  }

  Wire.requestFrom(deviceaddress, len);
  delay(100);
  while (Wire.available())
  {
    buf[i++] = Wire.read();
  }
  return i;
}

bool recdData()
{
  uint8_t pdata[48]; // Read cache array
  // Serial.println(i2c_readN(0x00, iic_read_buff, 48));
  if (i2c_readN(0x00, pdata, 32) == 32)
  {
    if (i2c_readN(0x20, &pdata[32], 16) == 16)
    {
      tof0.interface_mode = pdata[0x0c] & 0x07;
      tof0.id = pdata[0x0d];
      tof0.uart_baudrate = (uint32_t)(((uint32_t)pdata[0x10]) | ((uint32_t)pdata[0x11] << 8) | ((uint32_t)pdata[0x12] << 16) | ((uint32_t)pdata[0x13] << 24));
      tof0.system_time = (uint32_t)(((uint32_t)pdata[0x20]) | ((uint32_t)pdata[0x21] << 8) | ((uint32_t)pdata[0x22] << 16) | ((uint32_t)pdata[0x23] << 24));
      tof0.dis = (float)(((uint32_t)pdata[0x24]) | ((uint32_t)pdata[0x25] << 8) | ((uint32_t)pdata[0x26] << 16) | ((uint32_t)pdata[0x27] << 24)) / 1000;
      tof0.dis_status = (uint16_t)(((uint16_t)pdata[0x28]) | ((uint16_t)pdata[0x29] << 8));
      tof0.signal_strength = (uint16_t)(((uint16_t)pdata[0x2a]) | ((uint16_t)pdata[0x2ab] << 8));
      tof0.range_precision = pdata[0x2c];
    }
    else
      return false;
  }
  else
    return false;
  return true;
}

void setup()
{
  Wire.begin(5, 4); // initialise the connection
  Serial.begin(115200);
  // i2c_writeN(0x10, bbt, 4);
}

void loop()
{
  recdData();

  // Print data through the serial port
  Serial.print("id:");
  Serial.println(tof0.id);
  Serial.print("interface_mode:");
  Serial.println(tof0.interface_mode);
  Serial.print("uart_baudrate:");
  Serial.println(tof0.uart_baudrate);
  Serial.print("system_time:");
  Serial.println(tof0.system_time);
  Serial.print("dis:");
  Serial.println(tof0.dis);
  Serial.print("dis_status:");
  Serial.println(tof0.dis_status);
  Serial.print("signal_strength:");
  Serial.println(tof0.signal_strength);
  Serial.print("range_precision:");
  Serial.println(tof0.range_precision);
  Serial.println("");

  delay(1000); // Query every 1000ms
}
