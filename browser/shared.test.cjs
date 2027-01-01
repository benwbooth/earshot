// Browser-native API/cache tests plus original Main.benui input workflows against
// populated fixtures. Native SQLite restart persistence is checked separately.
const assert=require('node:assert/strict');
const test=require('node:test');
const fs=require('node:fs'),path=require('node:path'),http=require('node:http');
const os=require('node:os');
const {spawn}=require('node:child_process');
const {once}=require('node:events');
const {randomUUID}=require('node:crypto');

test('shared BenUI Backend preserves request ids, playlist ids, rollback and reopen',async()=>{
  const {chromium}=require(process.env.PLAYWRIGHT||'playwright');
  const root=process.env.EARSHOT_SHARED_WEB||path.resolve(__dirname,'../out/web');
  const track={key:'local:silent',title:'Local silent test',artist:'Test artist',duration:2,cover:''};
  const database={playlists:[{id:'liked',name:'Liked songs',special:true,tracks:[]}],albums:[]};
  let failLike=false,browser,server;
  const calls=[];
  try{
    server=http.createServer((req,res)=>{
      const url=new URL(req.url,'http://localhost'),method=url.pathname.slice(5);
      if(url.pathname==='/'){res.setHeader('content-type','text/html');res.end(url.searchParams.has('ui')?fs.readFileSync(path.join(root,'index.html')):'<!doctype html><title>Earshot service test</title>');return;}
      if(!url.pathname.startsWith('/api/')){
        const file=path.join(root,url.pathname);if(!fs.existsSync(file)){res.statusCode=404;res.end();return;}
        res.setHeader('content-type',file.endsWith('.mjs')?'text/javascript':'application/json');res.end(fs.readFileSync(file));return;
      }
      let raw='';req.on('data',chunk=>raw+=chunk);req.on('end',()=>{
        const body=raw?JSON.parse(raw):{};calls.push({method,body});res.setHeader('content-type','application/json');let data=null;
        const playlist=id=>database.playlists.find(p=>p.id===id);
        if(method==='playlists')data=database.playlists.map(({tracks,...p})=>({...p,count:tracks.length,covers:[]}));
        else if(method==='playlist')data=playlist(body.id)??null;
        else if(method==='savedAlbums')data=database.albums;
        else if(method==='radioStations')data=[{id:'test',name:'Local station',group:'Test stations',about:'Fixture station'}];
        else if(method==='home')data={tracks:[],albums:[],genres:[],eras:[]};
        else if(method==='forYou')data={needMore:true};
        else if(method==='events'){res.setHeader('content-type','text/event-stream');res.write(': ready\n\n');return;}
        else if(method==='createPlaylist'){
          if(playlist(body.client_id)){res.statusCode=409;data={error:'Duplicate playlist'};}
          else{database.playlists.push({id:body.client_id,name:body.name,special:false,tracks:body.tracks});data=body.client_id;}
        }else if(method==='setLiked'){
          if(failLike){res.statusCode=500;data={error:'Test persistence failure'};}
          else{const p=playlist('liked');p.tracks=p.tracks.filter(t=>t.key!==body.track.key);if(body.liked)p.tracks.push(body.track);}
        }else if(method==='renamePlaylist')playlist(body.id).name=body.name;
        else if(method==='removeFromPlaylist')playlist(body.id).tracks.splice(body.index,1);
        else if(method==='addToPlaylist') {playlist(body.id).tracks.push(...body.tracks);data=body.tracks.length;}
        else if(method==='search'){
          if(body.query==='denied'){res.statusCode=403;data={error:'Test access denied'};}
          else data={tracks:[track],query:body.query};
        }else{res.statusCode=404;data={error:'Unknown fixture method'};}
        res.end(JSON.stringify(data));
      });
    });
    await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
    browser=await chromium.launch({executablePath:process.env.CHROMIUM,headless:true,args:['--no-sandbox']});
    const page=await browser.newPage();page.setDefaultTimeout(5000);const errors=[];page.on('pageerror',e=>errors.push(e.message));
    await page.goto(`http://127.0.0.1:${server.address().port}`);
    await page.evaluate(async()=>{
      const [{Runtime},{register}]=await Promise.all([import('/benui/core.mjs'),import('/native.mjs')]);
      window.r=new Runtime();window.service=await register(r,null,{events:false});window.backend=service.backend.proxy;
    });
    assert.deepEqual(await page.evaluate(()=>JSON.parse(backend.playlists()).map(p=>p.id)),['liked']);
    const response=await page.evaluate(()=>new Promise(resolve=>{
      service.backend.event('reply').connect((request,json)=>resolve({request,data:JSON.parse(json)}));
      window.firstRequest=backend.search('local');
    }));
    assert.equal(response.request,await page.evaluate(()=>firstRequest));assert.equal(response.data.query,'local');
    const denied=await page.evaluate(()=>new Promise(resolve=>{
      service.backend.event('failed').connect((request,message)=>resolve({request,message}));window.deniedRequest=backend.search('denied');
    }));
    assert.equal(denied.request,await page.evaluate(()=>deniedRequest));assert.equal(denied.message,'Test access denied');
    const id=await page.evaluate(track=>backend.createPlaylist('Shared playlist',JSON.stringify([track])),track);
    assert.match(id,/^pl-web-[0-9a-f-]{36}$/);
    await page.evaluate(()=>service.settled());
    assert.equal(database.playlists.find(p=>p.id===id).name,'Shared playlist');
    assert.equal(await page.evaluate(id=>JSON.parse(backend.playlist(id)).tracks[0].title,id),track.title);
    assert.equal(calls.find(c=>c.method==='createPlaylist').body.client_id,id);
    await page.evaluate(async id=>{backend.renamePlaylist(id,'Renamed');await service.settled();},id);
    assert.equal(database.playlists.find(p=>p.id===id).name,'Renamed');
    await page.evaluate(async track=>{backend.setLiked(JSON.stringify(track),true);await service.settled();},track);
    assert.equal(await page.evaluate(key=>backend.isLiked(key),track.key),true);
    failLike=true;
    const optimistic=await page.evaluate(track=>{backend.setLiked(JSON.stringify(track),false);return backend.isLiked(track.key);},track);
    assert.equal(optimistic,false);await page.evaluate(()=>service.settled());
    assert.equal(await page.evaluate(key=>backend.isLiked(key),track.key),true);
    assert.ok((await page.evaluate(()=>r.diagnostics.map(d=>d.message))).some(message=>message.includes('Test persistence failure')));
    await page.evaluate(async()=>{r.dispose();const {Runtime}=await import('/benui/core.mjs');const {register}=await import('/native.mjs');window.r=new Runtime();window.service=await register(r,null,{events:false});window.backend=service.backend.proxy;});
    assert.equal(await page.evaluate(id=>JSON.parse(backend.playlist(id)).name,id),'Renamed');
    await page.evaluate(()=>r.dispose());assert.deepEqual(errors,[]);
    // The same original Main.benui now exercises real DOM input against the
    // deterministic populated fixture. Native SQLite persistence is covered below.
    failLike=false;
    database.playlists[0].tracks=Array.from({length:40},(_,index)=>({...track,key:`local:silent-${index}`,title:`Local silent test ${index+1}`}));
    page.setDefaultTimeout(10000);
    page.on('console',message=>{if(message.type()==='error'&&message.text().startsWith('BenUI '))errors.push(message.text());});
    await page.goto(`http://127.0.0.1:${server.address().port}/?ui=1`);
    await page.locator('[data-component-id="Sidebar.item"]').filter({hasText:'Liked songs'}).click();
    await page.getByText('Local silent test 1',{exact:true}).waitFor();
    const firstLike=page.getByRole('button',{name:'Remove from Liked songs',exact:true}).first();
    await firstLike.click();
    await page.waitForFunction(()=>!document.body.innerText.includes('Local silent test 1\n'));
    assert.equal(database.playlists[0].tracks.length,39);
    await page.getByRole('button',{name:'New playlist',exact:true}).click();
    const field=page.getByPlaceholder('Playlist name');
    await field.waitFor();
    assert.ok(await field.evaluate(input=>document.activeElement===input));
    await page.keyboard.type('Created through original QML');
    await page.getByRole('button',{name:'Create',exact:true}).click();
    await page.locator('[data-component-id="Sidebar.item"]').filter({hasText:'Created through original QML'}).waitFor();
    assert.ok(database.playlists.some(p=>p.name==='Created through original QML'));
    const start=Date.now();
    await page.reload();
    await page.locator('[data-component-id="Sidebar.item"]').filter({hasText:'Created through original QML'}).waitFor();
    console.log('Populated Main reload including playlist restore (ms)',Date.now()-start);
    assert.deepEqual(errors,[]);
  }finally{await browser?.close();await new Promise(resolve=>server?server.close(resolve):resolve());}
});

test('rebuilt native server serves shared modules and preserves browser library mutations',async()=>{
  const {chromium}=require(process.env.PLAYWRIGHT||'playwright');
  const root=process.env.EARSHOT_SHARED_WEB||path.resolve(__dirname,'../out/web');
  const binary=process.env.EARSHOT_SERVER_BIN||path.join(os.homedir(),'.local/state/ben-dev/earshot-web/bin/earshot-server');
  const data=fs.mkdtempSync(path.join(os.tmpdir(),'earshot-shared-http-'));
  let child,browser;
  const start=()=>new Promise((resolve,reject)=>{
    child=spawn(binary,['--server'],{env:{...process.env,EARSHOT_LISTEN:'127.0.0.1:0',EARSHOT_SERVER_HOLD:'1',EARSHOT_DATA_DIR:data,EARSHOT_WEB_DIR:root},stdio:['ignore','pipe','pipe']});
    let output='';const timer=setTimeout(()=>reject(new Error('Isolated Earshot server did not start.')),10000);
    child.on('error',error=>{clearTimeout(timer);reject(error);});
    child.on('exit',code=>{clearTimeout(timer);if(!output.includes('http://'))reject(new Error(`Isolated Earshot server exited (${code}).`));});
    child.stdout.on('data',chunk=>{output+=chunk;const match=/http:\/\/127\.0\.0\.1:(\d+)/.exec(output);if(match){clearTimeout(timer);resolve(`http://127.0.0.1:${match[1]}`);}});
  });
  const stop=async()=>{
    if(!child||child.exitCode!==null||child.signalCode!==null)return;
    const exited=once(child,'exit');child.kill('SIGTERM');
    const timer=setTimeout(()=>{if(child.exitCode===null)child.kill('SIGKILL');},3000);
    try{await exited;}finally{clearTimeout(timer);}
  };
  try{
    let base=await start();
    const call=async(method,body={})=>{const response=await fetch(`${base}/api/${method}`,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});return {status:response.status,data:await response.json()};};
    const id=`pl-web-${randomUUID()}`;
    assert.deepEqual(await call('createPlaylist',{name:'Native persistent',client_id:id}),{status:200,data:id});
    assert.equal((await call('createPlaylist',{name:'Do not overwrite',client_id:id})).status,409);
    assert.equal((await call('playlist',{id})).data.name,'Native persistent');
    assert.equal((await call('createPlaylist',{name:'Do not overwrite liked',client_id:'liked'})).status,400);
    const module=await fetch(`${base}/native.mjs`);assert.match(module.headers.get('content-type'),/javascript/);
    assert.equal(await module.text(),fs.readFileSync(path.join(root,'native.mjs'),'utf8'));
    browser=await chromium.launch({executablePath:process.env.CHROMIUM,headless:true,args:['--no-sandbox']});
    const page=await browser.newPage();page.setDefaultTimeout(5000);
    // No provider-facing view is created: API+cache acceptance uses the real
    // isolated server, while populated screen acceptance is a separate suite.
    await page.route('**/index.html',route=>route.fulfill({contentType:'text/html',body:'<!doctype html><title>Earshot native service acceptance</title>'}));
    await page.goto(`${base}/index.html`);
    await page.evaluate(async()=>{const {Runtime}=await import('/benui/core.mjs');const {register}=await import('/native.mjs');window.r=new Runtime();window.service=await register(r,null,{events:false});window.backend=service.backend.proxy;});
    const created=await page.evaluate(async()=>{const id=backend.createPlaylist('Created by shared BenUI boundary','[]');await service.settled();return id;});
    assert.equal((await call('playlist',{id:created})).data.name,'Created by shared BenUI boundary');
    await page.evaluate(async id=>{backend.renamePlaylist(id,'Renamed by shared boundary');await service.settled();},created);
    assert.equal((await call('playlist',{id:created})).data.name,'Renamed by shared boundary');
    await page.evaluate(()=>r.dispose());await browser.close();browser=null;
    await stop();base=await start();
    assert.equal((await call('playlist',{id:created})).data.name,'Renamed by shared boundary');
    browser=await chromium.launch({executablePath:process.env.CHROMIUM,headless:true,args:['--no-sandbox']});
    const restored=await browser.newPage();
    const failures=[];
    restored.on('pageerror',error=>failures.push(error.message));
    restored.on('console',message=>{if(message.type()==='error'&&message.text().startsWith('BenUI '))failures.push(message.text());});
    await restored.goto(base+'/');
    await restored.locator('[data-component-id="Sidebar.item"]').filter({hasText:'Renamed by shared boundary'}).waitFor({timeout:10000});
    assert.deepEqual(await restored.evaluate(async()=> (await import('/entry.mjs')).runtime.diagnostics.map(d=>d.message)),[]);
    assert.deepEqual(failures,[]);
  }finally{await browser?.close();await stop();fs.rmSync(data,{recursive:true,force:true});}
});
