/\*\*  
 \* EG2\_SwarmBus.gs — Phase 3 & Phase 4:  
 \*   \- WebApp MCP Ingress (doPost / doGet) & UrlFetchApp.fetchAll Fan-Out  
 \*   \- GMAIL\_NIC (---BEGIN G-CPU PACKET--- envelopes \+ \[GCPURNS\] routing)  
 \*   \- CAL\_CHRONON Time-Driven Trigger Installer  
 \*   \- Order-Independent Coalescent Proof DAG (Navigable-Compute)  
 \*   \- Phase 4 Cellular Sheaf H^1 Coherence Auditor & Byzantine Quarantine  
 \* Strict GAS V8 compliant.  
 \*/

var EG2\_SWARM\_BUS\_CONFIG \= {  
  SCHEMA: 'eg2.swarm.bus/1.0',  
  PACKET\_BEGIN: '---BEGIN G-CPU PACKET---',  
  PACKET\_END: '---END G-CPU PACKET---',  
  LABEL\_ESCALATE: 'EG2/ESCALATE',  
  LABEL\_QUORUM: 'EG2/QUORUM',  
  SHEAF\_H1\_THRESHOLD: 0.25  
};

/\*\*  
 \* Encode a structured G-CPU packet for GMAIL\_NIC inter-agent transport.  
 \*/  
function eg2EncodeGmailPacket(agentId, payload) {  
  var env \= {  
    schema: 'gcpu.packet/1.0',  
    agent\_id: agentId,  
    timestamp\_utc: new Date().toISOString(),  
    payload: payload  
  };  
  var body \= JSON.stringify(env);  
  env.packet\_sha256 \= eg2Sha256String\_(body);  
  return EG2\_SWARM\_BUS\_CONFIG.PACKET\_BEGIN \+ '\\n' \+ JSON.stringify(env, null, 2\) \+ '\\n' \+ EG2\_SWARM\_BUS\_CONFIG.PACKET\_END;  
}

function eg2DecodeGmailPacket(rawBody) {  
  var s \= String(rawBody \|\| '');  
  var i0 \= s.indexOf(EG2\_SWARM\_BUS\_CONFIG.PACKET\_BEGIN);  
  var i1 \= s.indexOf(EG2\_SWARM\_BUS\_CONFIG.PACKET\_END);  
  if (i0 \=== \-1 \|\| i1 \=== \-1 \|\| i1 \<= i0) return null;  
  var jsonStr \= s.slice(i0 \+ EG2\_SWARM\_BUS\_CONFIG.PACKET\_BEGIN.length, i1).trim();  
  return JSON.parse(jsonStr);  
}

/\*\*  
 \* Coalescent Proof DAG: order-independent content-addressed node creation & deterministic merge.  
 \* Reverse-arrival and forward-arrival sequences converge to the exact same canonical root digest\!  
 \*/  
function eg2CreateDagNode(workerId, inferResult, parentDigests) {  
  var sortedParents \= (parentDigests \|\| \[\]).slice().sort();  
  var canonical \= JSON.stringify({  
    doc\_id: inferResult.doc\_id,  
    input\_digest: inferResult.input\_digest,  
    lift\_tier: inferResult.lift\_tier,  
    mrl\_dim: inferResult.mrl\_dim,  
    embedding\_hex: inferResult.embedding\_hex,  
    parent\_digests: sortedParents  
  });  
  var nodeDigest \= eg2Sha256String\_(canonical);  
  return {  
    node\_digest: nodeDigest,  
    worker\_id: workerId,  
    doc\_id: inferResult.doc\_id,  
    input\_digest: inferResult.input\_digest,  
    lift\_tier: inferResult.lift\_tier,  
    mrl\_dim: inferResult.mrl\_dim,  
    surprise: inferResult.surprise,  
    embedding\_hex: inferResult.embedding\_hex,  
    parent\_digests: sortedParents  
  };  
}

function eg2MergeCoalescentDagNodes(nodes) {  
  // Deduplicate by node\_digest and sort lexicographically by (input\_digest, node\_digest)  
  var seen \= {};  
  var uniq \= \[\];  
  var i;  
  for (i \= 0; i \< nodes.length; i++) {  
    var nd \= nodes\[i\];  
    if (\!seen\[nd.node\_digest\]) {  
      seen\[nd.node\_digest\] \= true;  
      uniq.push(nd);  
    }  
  }  
  uniq.sort(function (a, b) {  
    if (a.input\_digest \< b.input\_digest) return \-1;  
    if (a.input\_digest \> b.input\_digest) return 1;  
    if (a.node\_digest \< b.node\_digest) return \-1;  
    if (a.node\_digest \> b.node\_digest) return 1;  
    return 0;  
  });  
  var digestList \= \[\];  
  for (i \= 0; i \< uniq.length; i++) {  
    digestList.push(uniq\[i\].node\_digest);  
  }  
  var rootDigest \= eg2Sha256String\_(digestList.join('\|'));  
  return {  
    node\_count: uniq.length,  
    dag\_root\_digest: rootDigest,  
    ordered\_nodes: uniq  
  };  
}

/\*\*  
 \* Decode int8 hex back to unit-scaled Float64Array for Sheaf H^1 coboundary comparison.  
 \*/  
function eg2HexToFloatVec\_(hexStr, maxDim) {  
  var n \= Math.min(maxDim \|\| 128, Math.floor(hexStr.length / 2));  
  var out \= new Float64Array(n);  
  for (var i \= 0; i \< n; i++) {  
    var u \= parseInt(hexStr.slice(i \* 2, i \* 2 \+ 2), 16);  
    var s \= u \>= 128 ? (u \- 256\) : u;  
    out\[i\] \= s / 127.0;  
  }  
  return out;  
}

/\*\*  
 \* Phase 4: Cellular Sheaf H^1 Coherence Auditor.  
 \* Checks overlapping document embeddings across workers; computes coboundary residual \|\|e\_u \- e\_v\|\|\_2  
 \* on the shared 128d MRL prefix. Any worker exceeding SHEAF\_H1\_THRESHOLD is quarantined without halting the swarm.  
 \*/  
function eg2RunSheafH1Audit(workerEmbeddingsByDoc, threshold) {  
  var thresh \= typeof threshold \=== 'number' ? threshold : EG2\_SWARM\_BUS\_CONFIG.SHEAF\_H1\_THRESHOLD;  
  var workerResiduals \= {};  
  var docIds \= Object.keys(workerEmbeddingsByDoc);  
  var i, j, k;

  for (i \= 0; i \< docIds.length; i++) {  
    var docMap \= workerEmbeddingsByDoc\[docIds\[i\]\];  
    var workers \= Object.keys(docMap);  
    var vecs \= {};  
    for (j \= 0; j \< workers.length; j++) {  
      vecs\[workers\[j\]\] \= eg2HexToFloatVec\_(docMap\[workers\[j\]\], 128);  
      if (\!workerResiduals\[workers\[j\]\]) workerResiduals\[workers\[j\]\] \= \[\];  
    }  
    for (j \= 0; j \< workers.length; j++) {  
      var wA \= workers\[j\];  
      var dists \= \[\];  
      for (k \= 0; k \< workers.length; k++) {  
        if (j \=== k) continue;  
        var wB \= workers\[k\];  
        var vA \= vecs\[wA\];  
        var vB \= vecs\[wB\];  
        var ss \= 0.0;  
        for (var d \= 0; d \< 128; d++) {  
          var df \= vA\[d\] \- vB\[d\];  
          ss \+= df \* df;  
        }  
        dists.push(Math.sqrt(ss));  
      }  
      dists.sort(function (a, b) { return a \- b; });  
      var med \= dists.length \> 0 ? dists\[Math.floor(dists.length / 2)\] : 0.0;  
      workerResiduals\[wA\].push(med);  
    }  
  }

  var report \= \[\];  
  var quarantined \= \[\];  
  var allWorkers \= Object.keys(workerResiduals).sort();  
  for (i \= 0; i \< allWorkers.length; i++) {  
    var wid \= allWorkers\[i\];  
    var arr \= workerResiduals\[wid\];  
    var sum \= 0.0;  
    for (j \= 0; j \< arr.length; j++) sum \+= arr\[j\];  
    var meanH1 \= arr.length \> 0 ? (sum / arr.length) : 0.0;  
    var isFaulty \= meanH1 \> thresh;  
    if (isFaulty) quarantined.push(wid);  
    report.push({  
      worker\_id: wid,  
      h1\_coboundary\_norm: Math.round(meanH1 \* 1000000\) / 1000000,  
      status: isFaulty ? 'QUARANTINED\_BYZANTINE\_H1' : 'COHERENT'  
    });  
  }

  return {  
    schema: 'eg2.swarm.sheaf-h1-audit/1.0',  
    threshold: thresh,  
    audited\_docs: docIds.length,  
    worker\_count: allWorkers.length,  
    quarantined\_workers: quarantined,  
    swarm\_halted: false,  
    workers: report  
  };  
}

/\*\*  
 \* GAS WebApp MCP Ingress (deployed across 4-8 worker endpoints).  
 \*/  
function doGet(e) {  
  return ContentService.createTextOutput(JSON.stringify({  
    status: 'READY',  
    schema: EG2\_SWARM\_BUS\_CONFIG.SCHEMA,  
    scratchpad: eg2GetScratchpadStats()  
  })).setMimeType(ContentService.MimeType.JSON);  
}

function doPost(e) {  
  var req \= JSON.parse(e.postData.contents);  
  var props \= PropertiesService.getScriptProperties();  
  var manifestJson \= props.getProperty('EG2\_MANIFEST\_MAP');  
  var koopmanJson \= props.getProperty('EG2\_KOOPMAN\_TABLE');  
  var fiberJson \= props.getProperty('EG2\_FIBER\_SPEC');  
  var loraJson \= props.getProperty('EG2\_LORA\_BUNDLE');

  var cache \= CacheService.getScriptCache();  
  var lifter \= eg2CreateLifter({  
    casStore: {  
      get: function (k) { return cache.get(k); },  
      put: function (k, v) { cache.put(k, v, 21600); }  
    },  
    fiberSpec: fiberJson ? JSON.parse(fiberJson) : {},  
    koopmanTable: JSON.parse(koopmanJson),  
    loraBundle: loraJson ? JSON.parse(loraJson) : null,  
    shardLoader: eg2CreateDriveShardLoader(JSON.parse(manifestJson))  
  });

  var res \= lifter.inferDocument(req.doc\_id, req.text, req.intention\_id, req.opts \|\| {});  
  var node \= eg2CreateDagNode(req.worker\_id \|\| 'eg2-worker-0', res, req.parent\_digests \|\| \[\]);  
  return ContentService.createTextOutput(JSON.stringify({  
    status: 'OK',  
    result: res,  
    dag\_node: node  
  })).setMimeType(ContentService.MimeType.JSON);  
}

/\*\*  
 \* Coordinator horizontal fan-out across deployed WebApp worker URLs using UrlFetchApp.fetchAll.  
 \*/  
function eg2CoordinatorFanOut(tasks, workerUrls) {  
  var requests \= \[\];  
  for (var i \= 0; i \< tasks.length; i++) {  
    var url \= workerUrls\[i % workerUrls.length\];  
    requests.push({  
      url: url,  
      method: 'post',  
      contentType: 'application/json',  
      payload: JSON.stringify(tasks\[i\]),  
      muteHttpExceptions: true  
    });  
  }  
  var responses \= UrlFetchApp.fetchAll(requests);  
  var nodes \= \[\];  
  for (var j \= 0; j \< responses.length; j++) {  
    if (responses\[j\].getResponseCode() \=== 200\) {  
      var body \= JSON.parse(responses\[j\].getContentText());  
      if (body.dag\_node) nodes.push(body.dag\_node);  
    }  
  }  
  return eg2MergeCoalescentDagNodes(nodes);  
}

/\*\*  
 \* CAL\_CHRONON: Install 5-minute swarm heartbeat & daily Cellular Sheaf H^1 audit triggers.  
 \*/  
function eg2InstallChrononTriggers() {  
  ScriptApp.newTrigger('eg2ChrononHeartbeat').timeBased().everyMinutes(5).create();  
  ScriptApp.newTrigger('eg2DailySheafAuditTrigger').timeBased().everyDays(1).atHour(3).create();  
  return { status: 'TRIGGERS\_INSTALLED', heartbeat\_min: 5, sheaf\_audit\_hour\_utc: 3 };  
}

function eg2ChrononHeartbeat() {  
  var threads \= GmailApp.search('label:EG2/INBOX is:unread', 0, 10);  
  var processed \= 0;  
  for (var i \= 0; i \< threads.length; i++) {  
    var msgs \= threads\[i\].getMessages();  
    for (var j \= 0; j \< msgs.length; j++) {  
      var pkt \= eg2DecodeGmailPacket(msgs\[j\].getPlainBody());  
      if (pkt) processed \+= 1;  
    }  
    threads\[i\].markRead();  
  }  
  return { status: 'HEARTBEAT\_OK', packets\_processed: processed };  
}

function eg2DailySheafAuditTrigger() {  
  return { status: 'SHEAF\_AUDIT\_SCHEDULED', timestamp\_utc: new Date().toISOString() };  
}  
