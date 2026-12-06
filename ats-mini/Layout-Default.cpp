#include "Common.h"
#include "Themes.h"
#include "Utils.h"
#include "Menu.h"
#include "Draw.h"

//
// "Violet" layout: sidebar on the right, station name on top-left,
// big frequency in the middle, band/mode + S-meter on a lower row.
//
void drawLayoutDefault()
{
  // Violet triangles background
  drawDecor();

  // Status icons along the top (name takes the top-left corner)
  drawSaveIndicator(V_SAVE_X, SAVE_OFFSET_Y);
  drawBleIndicator(V_BLE_X, BLE_OFFSET_Y);
  bool has_voltage = drawBattery(BATT_OFFSET_X, BATT_OFFSET_Y);
  drawWiFiIndicator(has_voltage ? V_WIFI_X : BATT_OFFSET_X - 13, WIFI_OFFSET_Y);

  // Set font we are going to use
  spr.setFont(&lgfx::fonts::Orbitron_Light_24);

  // Band and mode on the lower row, under the frequency
  drawBandAndMode(
    getCurrentBand()->bandName,
    bandModeDesc[currentMode],
    V_BAND_X, V_BAND_Y
  );

  if(switchThemeEditor())
  {
    spr.setTextDatum(TR_DATUM);
    spr.setTextColor(TH.text_warn);
    spr.drawString(TH.name, 319, BATT_OFFSET_Y + 17, FONT_SMALL);
  }

  // Frequency, units, and optionally a highlighted digit
  const int fx = (currentMode == FM) ? V_FREQ_X_FM : V_FREQ_X_AM;
  drawFrequency(
    currentFrequency,
    fx, FREQ_OFFSET_Y,
    fx + 5, FUNIT_OFFSET_Y,
    currentCmd == CMD_FREQ ? getFreqInputPos() + (pushAndRotate ? 0x80 : 0) : 100
  );

  // Station or channel name in the top-left corner
  const char *stationName = getStationName();
  if(*stationName == 0xFF)
    drawLongStationName(stationName + 1, 4, V_NAME_Y + 4);
  else if(*stationName)
    drawStationName(stationName, V_NAME_X, V_NAME_Y);

  // Sidebar menu on the right
  drawSideBar(currentCmd, V_MENU_X, MENU_OFFSET_Y);

  // S-meter on the lower row
  drawSMeter(getStrength(rssi), V_METER_X, V_METER_Y);

  // FM pilot (stereo) diamond
  drawStereoIndicator(V_METER_X, V_METER_Y,
    (currentMode==FM) && (fmStereoIdx!=FM_STEREO_MONO) && rx.getCurrentPilot());

  if(currentCmd == CMD_SCAN)
  {
    drawScanGraphs(currentFrequency);
  }
  else if(!drawStatus(STATUS_OFFSET_X, STATUS_OFFSET_Y))
  {
    // Show radio text if present, else show frequency scale
    if(*getRadioText() || *getProgramInfo())
      drawRadioText(STATUS_OFFSET_Y, STATUS_OFFSET_Y + 25);
    else
      drawScale(currentFrequency);
  }
}
