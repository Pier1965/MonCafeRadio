#pragma once

#ifdef LANG_IT
  constexpr const char* dow[7] = {"Dom", "Lun", "Mar", "Mer", "Gio", "Ven", "Sab"};
  constexpr const char* months[12] = {"Gen", "Feb", "Mar", "Apr", "Mag", "Giu", "Lug", "Ago", "Set", "Ott", "Nov", "Dic"};
#else
  constexpr const char* dow[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
  constexpr const char* months[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
#endif
