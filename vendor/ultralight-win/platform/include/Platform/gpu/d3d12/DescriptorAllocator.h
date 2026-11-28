#if defined(DRIVER_D3D12)
#pragma once
#include <d3d12.h>
#include <stdint.h>
#include <vector>
#include <map>
#include <stack>
#include <memory>
#include <wrl/client.h>
#include <Platform/gpu/d3d12/d3dx12.h>

namespace ultralight::platform {

class DescriptorPool;

///
/// Owning handle to a single descriptor, similar to std::unique_ptr (move-only, no reference
/// counting). The descriptor is returned to its pool when the handle is destroyed.
///
class DescriptorHandle {
public:
  ///
  /// Create a null handle.
  ///
  DescriptorHandle();

  DescriptorHandle(DescriptorPool* pool, ID3D12DescriptorHeap* heap, D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle);

  ///
  /// Move constructor (copying is not allowed).
  ///
  DescriptorHandle(DescriptorHandle&& other);

  ///
  /// Move assignment (copy assignment is not allowed).
  ///
  DescriptorHandle& operator=(DescriptorHandle&& other);

  ~DescriptorHandle();

  DescriptorPool* descriptor_pool() const { return descriptor_pool_; }

  ID3D12DescriptorHeap* descriptor_heap() const { return descriptor_heap_; }

  D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle() const { return cpu_handle_; }

protected:
  // No copies, only move allowed
  DescriptorHandle(const DescriptorHandle&) = delete;
  DescriptorHandle& operator= (const DescriptorHandle&) = delete;

  DescriptorPool* descriptor_pool_;
  ID3D12DescriptorHeap* descriptor_heap_;
  D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle_;
};

///
/// Free-list allocator for descriptors of a certain heap type. Heaps are never released back to the
/// system.
///
class DescriptorPool {
public:
  DescriptorPool(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type);

  DescriptorHandle Create();

  D3D12_DESCRIPTOR_HEAP_TYPE type() const { return type_; }

protected:
  ID3D12DescriptorHeap* CreateNewHeap();

  void Free(DescriptorHandle* handle);

  ID3D12Device* device_;
  D3D12_DESCRIPTOR_HEAP_TYPE type_;
  static const uint32_t num_descriptors_per_heap_ = 256;
  size_t descriptor_size_ = 0;
  size_t remaining_free_handles_ = 0;
  ID3D12DescriptorHeap* current_heap_ = nullptr;
  D3D12_CPU_DESCRIPTOR_HANDLE current_handle_ = { 0 };
  std::vector<Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>> active_heaps_;
  std::stack<DescriptorHandle> free_list_;
  friend class DescriptorHandle;
};

///
/// Front-end over one DescriptorPool per descriptor heap type.
///
class DescriptorAllocator {
public:
  DescriptorAllocator(ID3D12Device* device);

  ///
  /// Create a single descriptor of a certain heap type.
  ///
  /// @return  Returns an owning handle to the new descriptor.
  ///
  DescriptorHandle Create(D3D12_DESCRIPTOR_HEAP_TYPE type);

protected:
  std::unique_ptr<DescriptorPool> pool_by_type_[D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES];
};

///
/// Fixed-size shader-visible ring buffer for passing descriptor tables to the GPU.
///
class GPUDescriptorRingBuffer {
public:
  GPUDescriptorRingBuffer(ID3D12Device* device);

  ///
  /// Copy the given descriptors into the ring as one contiguous table.
  ///
  /// @return  Returns the GPU handle of the start of the table.
  ///
  D3D12_GPU_DESCRIPTOR_HANDLE StoreTable(DescriptorHandle* cbv0, DescriptorHandle* srv0, DescriptorHandle* srv1, DescriptorHandle* srv2, DescriptorHandle* srv3);

  ID3D12DescriptorHeap* descriptor_heap() const { return cbv_srv_uav_gpu_descriptor_heap_.Get(); }

  ///
  /// Get the size of the shader-visible heap, in bytes.
  ///
  uint64_t heap_bytes() const { return (uint64_t)num_descriptors_ * (uint64_t)descriptor_size_; }

protected:
  ID3D12Device* device_;
  static const uint32_t num_descriptors_ = 16384 * 4;
  Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cbv_srv_uav_gpu_descriptor_heap_;
  CD3DX12_CPU_DESCRIPTOR_HANDLE current_cpu_handle_;
  CD3DX12_GPU_DESCRIPTOR_HANDLE current_gpu_handle_;
  INT descriptor_size_ = 0;
  size_t remaining_handles_ = 0;
};

} // namespace ultralight::platform

#endif // if defined(DRIVER_D3D12)
