
#version 430 core

#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_arithmetic : require

layout(local_size_x = 256) in;

#define GROUP_SIZE 256

layout(std430, binding = 0) readonly buffer VisibilityBuffer
{
    uint visibility[];
};

layout(std430, binding = 1) writeonly buffer VisibleIndicesBuffer
{
    uint visibleIndices[];
};

layout(std430, binding = 2) buffer CounterBuffer
{
    uint visibleCount;
};

shared uint subgroupTotals[GROUP_SIZE];
shared uint subgroupOffsets[GROUP_SIZE];
shared uint groupBase;
uniform uint instanceCount;

void main() {
    uint localID = gl_LocalInvocationID.x;
    uint globalID = gl_GlobalInvocationID.x;

    // 1. Load visibility
    uint visible = 0u;

    if (globalID < instanceCount)
        visible = (visibility[globalID] != 0u) ? 1u : 0u;

    // 2. Sum
    // Exclusive prefix sum
    uint localOffset = subgroupExclusiveAdd(visible);
    // Total sum
    uint subgroupTotal = subgroupAdd(visible);

    // 3. Save offset
    if (subgroupElect()) {
        subgroupTotals[gl_SubgroupID] = subgroupTotal;
    }

    barrier();

    // 4. Prefix sum subgroup offset
    if (subgroupElect()) {
        uint offset = 0u;

        for (uint i = 0u; i < gl_SubgroupID; i++) {
            offset += subgroupTotals[i];
        }

        subgroupOffsets[gl_SubgroupID] = offset;
    }

    // 5. Atomic reserve once per workgroup
    if (localID == 0u) {
        uint groupTotal = 0u;

        for (uint i = 0u; i < gl_NumSubgroups; i++) {
            groupTotal += subgroupTotals[i];
        }

        groupBase = atomicAdd(visibleCount, groupTotal);
    }

    barrier();

    // 6. Scatter
    if (visible != 0u && globalID < instanceCount) {
        uint destination =
            groupBase +
                subgroupOffsets[gl_SubgroupID] +
                localOffset;

        visibleIndices[destination] = globalID;
    }
}
