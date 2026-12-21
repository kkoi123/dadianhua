const vm=require('vm'),assert=require('assert'),s=require('fs').readFileSync(__dirname+'/../static/app.js','utf8')
async function test(seq,status){
 const d={},calls=[],ctx={setTimeout:f=>f(),$:k=>d[k]??={querySelectorAll:()=>[]},refresh:async()=>{},renderApn:()=>{},api:async(p,o)=>{calls.push(o.body.op);const v=seq.shift();if(typeof v==='number')throw Object.assign(Error('test'),{status:v});return v}}
 const run=vm.runInNewContext(s.slice(s.indexOf('  let apnEpoch='),s.indexOf("  $('apn-open').onclick"))+";apnInfo={home:'45412',old:'_'};loadApn",ctx)
 await run('cmhk')
 assert.equal(calls.filter(c=>c==='save').length,1)
 assert(d['apn-result'].textContent.includes(status),d['apn-result'].textContent)
 console.log(calls.join(','),status)
}
const saved={ok:true,home:'45412',mode:'manual',old:'cmhk',active:'cmhk',status:'saved'}
;(async()=>{await test([{status:'running'},502,504,{status:'running'},saved],'已保存');await test([502,503,{...saved,status:'restored'}],'恢复原设置');await test([0,{...saved,mode:'auto'}],'不一致');await test([403],'test')})()
