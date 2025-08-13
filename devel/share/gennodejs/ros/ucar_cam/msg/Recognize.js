// Auto-generated. Do not edit!

// (in-package ucar_cam.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------

class Recognize {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.sum_yes = null;
      this.sum_not = null;
      this.sum_long = null;
      this.sum_short = null;
    }
    else {
      if (initObj.hasOwnProperty('sum_yes')) {
        this.sum_yes = initObj.sum_yes
      }
      else {
        this.sum_yes = 0;
      }
      if (initObj.hasOwnProperty('sum_not')) {
        this.sum_not = initObj.sum_not
      }
      else {
        this.sum_not = 0;
      }
      if (initObj.hasOwnProperty('sum_long')) {
        this.sum_long = initObj.sum_long
      }
      else {
        this.sum_long = 0;
      }
      if (initObj.hasOwnProperty('sum_short')) {
        this.sum_short = initObj.sum_short
      }
      else {
        this.sum_short = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type Recognize
    // Serialize message field [sum_yes]
    bufferOffset = _serializer.uint8(obj.sum_yes, buffer, bufferOffset);
    // Serialize message field [sum_not]
    bufferOffset = _serializer.uint8(obj.sum_not, buffer, bufferOffset);
    // Serialize message field [sum_long]
    bufferOffset = _serializer.uint8(obj.sum_long, buffer, bufferOffset);
    // Serialize message field [sum_short]
    bufferOffset = _serializer.uint8(obj.sum_short, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type Recognize
    let len;
    let data = new Recognize(null);
    // Deserialize message field [sum_yes]
    data.sum_yes = _deserializer.uint8(buffer, bufferOffset);
    // Deserialize message field [sum_not]
    data.sum_not = _deserializer.uint8(buffer, bufferOffset);
    // Deserialize message field [sum_long]
    data.sum_long = _deserializer.uint8(buffer, bufferOffset);
    // Deserialize message field [sum_short]
    data.sum_short = _deserializer.uint8(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 4;
  }

  static datatype() {
    // Returns string type for a message object
    return 'ucar_cam/Recognize';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '673291536730f096f68c555e988a0f63';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    uint8 sum_yes
    uint8 sum_not
    uint8 sum_long
    uint8 sum_short
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new Recognize(null);
    if (msg.sum_yes !== undefined) {
      resolved.sum_yes = msg.sum_yes;
    }
    else {
      resolved.sum_yes = 0
    }

    if (msg.sum_not !== undefined) {
      resolved.sum_not = msg.sum_not;
    }
    else {
      resolved.sum_not = 0
    }

    if (msg.sum_long !== undefined) {
      resolved.sum_long = msg.sum_long;
    }
    else {
      resolved.sum_long = 0
    }

    if (msg.sum_short !== undefined) {
      resolved.sum_short = msg.sum_short;
    }
    else {
      resolved.sum_short = 0
    }

    return resolved;
    }
};

module.exports = Recognize;
