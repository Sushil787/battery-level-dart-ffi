import 'dart:async';
import 'dart:ffi';

final _lib = DynamicLibrary.open('native/libbattery.dylib');

final int Function() batteryLevel =
    _lib.lookupFunction<Int32 Function(), int Function()>('battery_level');

