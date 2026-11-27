{
  "targets": [
    {
      "target_name": "xarq_sort",
      "sources": [ "xarq_sort.cpp" ],
      "include_dirs": [ "../" ],
      "cflags!": [ "-fno-exceptions" ],
      "cflags_cc!": [ "-fno-exceptions" ],
      "defines": [ "NAPI_DISABLE_CPP_EXCEPTIONS" ],
      "libraries": [],
      "dependencies": [ "node-addon-api" ]
    }
  ]
}