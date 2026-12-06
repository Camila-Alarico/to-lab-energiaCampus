#pragma once

// hour es un indice desde el inicio: 0 = dia 1 00:00, 24 = dia 2 00:00.
inline int hourOfDay(int hour) { return hour % 24; }
inline int dayOf(int hour) { return hour / 24 + 1; }
// Franja nocturna: 00:00 a 05:59
inline bool isNightHour(int hour) { return hourOfDay(hour) < 6; }