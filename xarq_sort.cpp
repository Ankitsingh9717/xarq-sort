/*
 * XARQ Sort Node.js Native Addon (N-API)
 * Build with: npm install && npm run build
 */

#include <napi.h>
#include <vector>
#include <cstdint>
#include <chrono>
#include "xarq_sort.h"

Napi::Value SortArray(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (info.Length() < 1 || !info[0].IsTypedArray()) {
        Napi::TypeError::New(env, "Expected a typed array").ThrowAsMismatch();
        return env.Undefined();
    }
    
    auto typedArray = info[0].As<Napi::TypedArray>();
    auto elementType = typedArray.TypeName();
    
    if (elementType != "Int64Array") {
        Napi::TypeError::New(env, "Expected Int64Array").ThrowAsMismatch();
        return env.Undefined();
    }
    
    size_t length = typedArray.Length();
    int64_t* data = static_cast<int64_t*>(typedArray.Data());
    
    // Sort in-place
    xarq_sort::sort(data, length);
    
    return info[0];
}

Napi::Value SortArrayNew(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (info.Length() < 1 || !info[0].IsTypedArray()) {
        Napi::TypeError::New(env, "Expected a typed array").ThrowAsMismatch();
        return env.Undefined();
    }
    
    auto typedArray = info[0].As<Napi::TypedArray>();
    auto elementType = typedArray.TypeName();
    
    if (elementType != "Int64Array") {
        Napi::TypeError::New(env, "Expected Int64Array").ThrowAsMismatch();
        return env.Undefined();
    }
    
    size_t length = typedArray.Length();
    int64_t* inputData = static_cast<int64_t*>(typedArray.Data());
    
    // Create new array
    Napi::Int64Array newArray = Napi::Int64Array::New(env, length);
    int64_t* outputData = static_cast<int64_t*>(newArray.Data());
    
    // Copy data
    std::copy(inputData, inputData + length, outputData);
    
    // Sort
    xarq_sort::sort(outputData, length);
    
    return newArray;
}

Napi::Value Benchmark(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected size number").ThrowAsMismatch();
        return env.Undefined();
    }
    
    uint32_t size = info[0].As<Napi::Number>().Uint32Value();
    
    std::vector<int64_t> data(size);
    
    // Fill with pseudo-random data
    for (size_t i = 0; i < size; i++) {
        data[i] = static_cast<int64_t>(i * 1234567890123456789ULL % 9223372036854775807ULL) - 4611686018427387903LL;
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    xarq_sort::sort(data.data(), size);
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    return Napi::Number::New(env, duration.count() / 1000.0);
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set(Napi::String::New(env, "sort"), 
                Napi::Function::New(env, SortArray));
    exports.Set(Napi::String::New(env, "sorted"), 
                Napi::Function::New(env, SortArrayNew));
    exports.Set(Napi::String::New(env, "benchmark"), 
                Napi::Function::New(env, Benchmark));
    exports.Set(Napi::String::New(env, "version"), 
                Napi::String::New(env, "1.0.0"));
    
    return exports;
}

NODE_API_MODULE(NODE_GYP_MODULE_NAME, Init)