#### Using Config.h to set up project settings
##### 1. Choosing between raw ADC channels or conversion using ADS1015 ADC converters
- open ```config.h``` and set the ```ADCS_CONVERTERS_ENABLE``` define val to 1. This will bypass all raw ADC conversions, and use the native ADS1015 converters 

