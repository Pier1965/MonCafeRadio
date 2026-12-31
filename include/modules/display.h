#pragma once
#if defined(OLEDJMDO)
    #include "modules/displays/oled.h"
#elif defined(NEXTOUCH)
    #include "modules/displays/nextion.h"
#elif defined(ST7789)
    #include"modules/displays/ST7789-TFT.h"
#endif
    


