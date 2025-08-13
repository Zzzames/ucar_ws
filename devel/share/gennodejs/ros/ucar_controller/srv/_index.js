
"use strict";

let GetBatteryInfo = require('./GetBatteryInfo.js')
let GetMaxVel = require('./GetMaxVel.js')
let GetSensorTF = require('./GetSensorTF.js')
let SetSensorTF = require('./SetSensorTF.js')
let SetLEDMode = require('./SetLEDMode.js')
let SetMaxVel = require('./SetMaxVel.js')

module.exports = {
  GetBatteryInfo: GetBatteryInfo,
  GetMaxVel: GetMaxVel,
  GetSensorTF: GetSensorTF,
  SetSensorTF: SetSensorTF,
  SetLEDMode: SetLEDMode,
  SetMaxVel: SetMaxVel,
};
