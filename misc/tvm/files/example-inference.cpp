#include <dlpack/dlpack.h>
#include <tvm/ffi/container/tensor.h>
#include <tvm/ffi/extra/module.h>
#include <tvm/ffi/function.h>

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

namespace ffi = tvm::ffi;

// Simple CPU allocator compatible with ffi::Tensor::FromNDAlloc
struct CPUAlloc {
  void AllocData(DLTensor* tensor) {
    tensor->data = std::malloc(ffi::GetDataSize(*tensor));
  }
  void FreeData(DLTensor* tensor) {
    std::free(tensor->data);
  }
};

ffi::Tensor MakeCPUFloatTensor(ffi::Shape shape, float fill_val = 0.0f) {
  DLDataType f32{kDLFloat, 32, 1};
  DLDevice cpu{kDLCPU, 0};
  ffi::Tensor t = ffi::Tensor::FromNDAlloc(CPUAlloc(), shape, f32, cpu);
  float* ptr = static_cast<float*>(t.data_ptr());
  int64_t n = t.numel();
  for (int64_t i = 0; i < n; ++i) {
    ptr[i] = fill_val;
  }
  return t;
}

int main() {
  // 1. Load the compiled executable library exported from Python
  ffi::Module ex = ffi::Module::LoadFromFile("./mlp_deploy.so");

  // 2. Instantiate and initialize the Relax Virtual Machine
  // Device: kDLCPU (1), device_id: 0, allocator_type: 2 (PooledAllocator)
  ffi::Module vm = ex->GetFunction("vm_load_executable").value()().cast<ffi::Module>();
  vm->GetFunction("vm_initialization").value()(
      static_cast<int>(kDLCPU), 0, 2,
      static_cast<int>(kDLCPU), 0, 2);

  // 3. Allocate input tensor (batch=4, features=784) and dummy weights
  ffi::Tensor input = MakeCPUFloatTensor({4, 784}, 0.5f);
  ffi::Tensor fc1_w = MakeCPUFloatTensor({256, 784}, 0.01f);
  ffi::Tensor fc1_b = MakeCPUFloatTensor({256}, 0.0f);
  ffi::Tensor fc2_w = MakeCPUFloatTensor({10, 256}, 0.01f);
  ffi::Tensor fc2_b = MakeCPUFloatTensor({10}, 0.0f);

  // 4. Invoke the compiled "forward" function
  ffi::Function forward = vm->GetFunction("forward").value();
  ffi::Tensor output = forward(input, fc1_w, fc1_b, fc2_w, fc2_b).cast<ffi::Tensor>();

  // 5. Inspect output directly (on CPU, data_ptr() is host-accessible)
  std::cout << "Output shape: (" << output.size(0) << ", " << output.size(1) << ")\n";
  const float* out_ptr = static_cast<const float*>(output.data_ptr());
  std::cout << "First batch logits: ";
  for (int i = 0; i < 10; ++i) {
    std::cout << out_ptr[i] << " ";
  }
  std::cout << "\n";

  return 0;
}
