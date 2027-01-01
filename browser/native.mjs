// Browser implementations of Earshot's native service boundary. All views,
// navigation, queue policy and playback behavior come from the desktop BenUI scene.
import {BrowserMedia} from './benui/media.mjs';

const parse=value=>typeof value==='string'?JSON.parse(value):value;
const copy=value=>structuredClone(value);
const tracks=value=>{const items=parse(value);return Array.isArray(items)?items:[items];};
async function mapLibrary(items,fn) {
  const result=new Array(items.length);let next=0;
  await Promise.all(Array.from({length:Math.min(4,items.length)},async()=>{
    while(next<items.length){const index=next++;result[index]=await fn(items[index]);}
  }));
  return result;
}

export async function register(runtime,renderer,options={}) {
  const media=new BrowserMedia({allowCrossOrigin:true,onError:error=>notify(error.message)});
  const backend=runtime.registerSingleton('Backend',node=>{
    node.values.set('libraryRevision',0);node.values.set('canPlay',true);
    node.event('reply');node.event('failed');
  });
  const notify=message=>{
    runtime.report(new Error(message),'Earshot');
    runtime.singleton('Nav')?.notify(message);
  };
  const api=async(method,body={})=>{
    const response=await fetch(`/api/${encodeURIComponent(method)}`,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body),credentials:'same-origin'});
    const raw=await response.text();let value;
    try{value=raw?JSON.parse(raw):null;}catch{throw new Error('Earshot returned an invalid response.');}
    if(!response.ok)throw new Error(value?.error||`Earshot request failed (${response.status}).`);
    return value;
  };
  const loadLibrary=async()=>{
    const [summaries,albums]=await Promise.all([api('playlists'),api('savedAlbums')]);
    if(!Array.isArray(summaries)||!Array.isArray(albums))throw new Error('Earshot returned an invalid library snapshot.');
    const playlists=await mapLibrary(summaries,p=>api('playlist',{id:p.id}));
    if(playlists.some(p=>!p||!Array.isArray(p.tracks)))throw new Error('Earshot returned an incomplete playlist.');
    return {playlists,albums};
  };
  let base=await loadLibrary(),view=copy(base),sequence=0,pending=[],writes=Promise.resolve();
  const stations=await api('radioStations');
  const groups=[];
  for(const station of stations){let group=groups.find(g=>g.name===station.group);if(!group){group={name:station.group,stations:[]};groups.push(group);}group.stations.push(station);}
  const revise=()=>backend.set('libraryRevision',backend.get('libraryRevision')+1);
  const rebuild=()=>{view=copy(base);for(const operation of pending)operation.apply(view);revise();};
  const commit=(method,body,apply=()=>{})=>{
    const operation={method,body,apply};pending.push(operation);rebuild();
    writes=writes.then(async()=>{
      let error;
      try{await api(method,body);operation.apply(base);}catch(failed){error=failed;}
      pending=pending.filter(item=>item!==operation);
      try{base=await loadLibrary();}catch(failed){error??=failed;}
      rebuild();if(error)notify(error.message);
    });
    return writes;
  };
  const enqueue=(method,body={})=>{
    const id=++sequence;
    api(method,body).then(value=>backend.event('reply')(id,JSON.stringify(value)),error=>backend.event('failed')(id,error.message));
    return id;
  };
  const playlist=id=>view.playlists.find(p=>p.id===id);
  const summary=p=>({...p,count:p.tracks.length,duration:p.tracks.reduce((sum,t)=>sum+(Number(t.duration)||0),0),covers:[...new Set(p.tracks.map(t=>t.cover).filter(Boolean))].slice(0,4)});
  const mutatePlaylist=(state,id,update)=>{const p=state.playlists.find(p=>p.id===id);if(p)update(p);};
  const audioLoad=async(kind,target,start=0)=>{
    const generation=++audioGeneration;media.stop();
    let url;
    if(kind==='audio')url=target;
    else if(kind==='yt')url=`/api/youtube-audio?v=${encodeURIComponent(target)}`;
    else if(kind==='sc')url=`/api/soundcloud-audio?id=${encodeURIComponent(target)}`;
    else if(kind==='mc')url=(await api('streamUrl',{track:{key:`mc:${target}`,service:'mixcloud',mixcloudKey:target}})).url;
    else throw new Error(`Unknown Earshot audio source: ${kind}`);
    if(generation!==audioGeneration)return false;
    await media.load(url,{start,autoplay:true});return true;
  };
  let audioGeneration=0;
  Object.assign(backend.methods,{
    home:()=>enqueue('home'),genre:id=>enqueue('genre',{id}),era:id=>enqueue('era',{id}),
    search:query=>enqueue('search',{query}),
    searchYoutubeAlbums:(query,next,preferMusic)=>enqueue('searchYoutubeAlbums',{query,next,preferMusic:!!preferMusic}),
    searchBandcamp:query=>enqueue('searchBandcamp',{query}),searchSoundcloud:query=>enqueue('searchSoundcloud',{query}),
    searchMixcloud:query=>enqueue('searchMixcloud',{query}),searchArchive:query=>enqueue('searchArchive',{query}),
    browse:(service,tag)=>enqueue('browse',{service,tag}),bandcampTags:()=>enqueue('bandcampTags'),
    bandcampTag:(tag,slice,next)=>enqueue('bandcampTag',{tag,slice,next}),stream:track=>enqueue('stream',parse(track)),
    radioMore:(track,video)=>enqueue('radioMore',{track:parse(track),video}),forYou:refresh=>enqueue('forYou',{refresh:!!refresh}),
    album:id=>enqueue('album',{id}),artist:id=>enqueue('artist',{id}),radio:subreddit=>enqueue('radio',{subreddit}),
    resolve:track=>enqueue('resolve',parse(track)),importPlaylist:url=>enqueue('importPlaylist',{url}),
    call:(method,body)=>enqueue(method,parse(body||'{}')),
    radioStations:()=>JSON.stringify(groups),
    playlists:()=>JSON.stringify(view.playlists.map(p=>{const {tracks,...rest}=summary(p);return rest;})),
    playlist:id=>JSON.stringify(playlist(id)?summary(playlist(id)):null),
    savedAlbums:()=>JSON.stringify(view.albums),
    isLiked:key=>!!playlist('liked')?.tracks.some(t=>t.key===key),
    isAlbumSaved:id=>view.albums.some(a=>a.id===id),
    createPlaylist:(name,raw)=>{
      const id=`pl-web-${crypto.randomUUID()}`,items=raw?tracks(raw):[];
      commit('createPlaylist',{name,tracks:items,client_id:id},state=>state.playlists.push({id,name,special:false,tracks:items}));
      return id;
    },
    renamePlaylist:(id,name)=>commit('renamePlaylist',{id,name},state=>mutatePlaylist(state,id,p=>{p.name=name;})),
    deletePlaylist:id=>commit('deletePlaylist',{id},state=>{state.playlists=state.playlists.filter(p=>p.id!==id);}),
    addToPlaylist:(id,raw)=>{
      const existing=playlist(id);if(!existing)throw new Error('This playlist no longer exists.');
      const known=new Set(existing.tracks.map(t=>t.key)),items=tracks(raw).filter(t=>{if(!t?.key||known.has(t.key))return false;known.add(t.key);return true;});
      commit('addToPlaylist',{id,tracks:items},state=>mutatePlaylist(state,id,p=>p.tracks.push(...items)));return items.length;
    },
    removeFromPlaylist:(id,index)=>commit('removeFromPlaylist',{id,index},state=>mutatePlaylist(state,id,p=>p.tracks.splice(index,1))),
    moveInPlaylist:(id,from,to)=>commit('moveInPlaylist',{id,from,to},state=>mutatePlaylist(state,id,p=>{if(from>=0&&to>=0&&from<p.tracks.length&&to<p.tracks.length)[p.tracks[from],p.tracks[to]]=[p.tracks[to],p.tracks[from]];})),
    setLiked:(raw,liked)=>{
      const track=parse(raw);commit('setLiked',{track,liked},state=>mutatePlaylist(state,'liked',p=>{p.tracks=p.tracks.filter(t=>t.key!==track.key);if(liked)p.tracks.push(track);}));
    },
    setAlbumSaved:(raw,saved)=>{
      const album=parse(raw);commit('setAlbumSaved',{album,saved},state=>{state.albums=state.albums.filter(a=>a.id!==album.id);if(saved)state.albums.unshift(album);});
    },
    recordPlay:raw=>commit('recordPlay',{track:parse(raw)}),
    rememberVideo:(key,video)=>{
      const known=JSON.parse(localStorage.getItem('earshot.video-cache')||'{}');known[key]=video;localStorage.setItem('earshot.video-cache',JSON.stringify(known));
    },
    desktop:()=> 'web',rememberWindowWithKde:()=>false,allowStatePersistence:()=>true,
    openWebUi:()=>{const id=++sequence;queueMicrotask(()=>backend.event('reply')(id,JSON.stringify({url:location.origin})));return id;},
    setWaveformActive:active=>{try{media.enableLevels(!!active);}catch(error){notify(error.message);}},
    waveformLevels:()=>media.levels().map(v=>v.toFixed(3)).join(','),
    _audioLoad:(kind,target,start)=>{audioLoad(kind,target,start).catch(error=>{if(error!==media.lastError)media.fail(error);});return true;},
    _audioPlay:()=>media.play().catch(error=>{media.fail(error);notify(error.message);}),
    _audioPause:()=>media.pause(),_audioStop:()=>{audioGeneration++;media.stop();},
    _audioSeek:seconds=>media.seek(seconds),_audioSetVolume:volume=>media.setVolume(volume/100),
    _audioStatus:()=>JSON.stringify(media.status()),
  });
  backend.disposers.push(()=>media.dispose());
  if(options.events!==false&&globalThis.EventSource){
    const events=new EventSource('/api/events');
    events.addEventListener('library',()=>{
      writes=writes.then(async()=>{try{base=await loadLibrary();rebuild();}catch(error){notify(error.message);}});
    });backend.disposers.push(()=>events.close());
  }
  return {backend,media,settled:()=>writes};
}
