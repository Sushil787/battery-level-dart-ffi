import 'dart:ffi';

final _lib = DynamicLibrary.open('native/libmathx.dylib');

final int Function(int, int) add =
    _lib.lookupFunction<Int32 Function(Int32, Int32), int Function(int, int)>('add');
