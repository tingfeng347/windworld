// Exercise the real pipeline cache and descriptors without a browser GPU.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const test = require('node:test');

test('cutout shadows coexist with coverage, equal and vertex-only passes', async () => {
  const create = vm.runInNewContext(fs.readFileSync('web/webgpu.js','utf8') + '\nwebGPU', {
    canvas:{getContext:() => ({configure(){}})},
    navigator:{gpu:{getPreferredCanvasFormat:() => 'bgra8unorm'}},
    GPUColorWrite:{ALL:15}
  });
  const pipelines = [];
  const backend = await create({}, {
    createShaderModule:() => ({getCompilationInfo:async () => ({messages:[]})}),
    createSampler(){},
    createRenderPipeline(spec) { pipelines.push(spec); return spec; },
    createCommandEncoder:() => ({beginRenderPass:() => ({setPipeline(){}, draw(){}, end(){}})})
  });
  const attachment = format => [{texture:{format,createView(){}},views:new Map()},0,0];
  const depth = attachment('depth32float'), color = attachment('rgba16float');
  backend.begin();
  function draw(target, mode, fragment='mask') {
    backend.pass(target,depth,false,1,false);
    backend.draw([0,'screen',fragment,mode,false,false,3,1,0],null,[]);
    backend.end();
  }
  draw(null,1);
  draw(color,1);
  draw(null,1);
  draw(color,'coverage');
  draw(color,'equal');
  draw(null,1,'');
  assert.equal(pipelines.length,5);
  assert.equal(pipelines[0].fragment.targets.length,0);
  assert.equal(pipelines[0].depthStencil.depthWriteEnabled,true);
  assert.equal(pipelines[1].fragment.targets[0].format,'rgba16float');
  assert.equal(pipelines[2].fragment.targets[0].writeMask,0);
  assert.equal(pipelines[3].depthStencil.depthCompare,'equal');
  assert.equal(pipelines[3].depthStencil.depthWriteEnabled,false);
  assert.equal(pipelines[4].fragment,undefined);
});
