// temperature_sensor.h

#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H

// Forward declaration of the opaque structure
typedef struct TemperatureSensor TemperatureSensor;

// Function prototypes
TemperatureSensor* temperature_sensor_create(void);
void temperature_sensor_destroy(TemperatureSensor* sensor);
float temperature_sensor_read(TemperatureSensor* sensor);

#endif // TEMPERATURE_SENSOR_H