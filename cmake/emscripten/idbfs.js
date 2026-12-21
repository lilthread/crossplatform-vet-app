Module.preRun = Module.preRun || [];
Module.preRun.push(() => {
  FS.mkdir('/data');
  FS.mount(IDBFS, { autoPersist: true }, '/data');
  addRunDependency('idbfs');
  FS.syncfs(true, (err) => {
    if (err) console.error(err);
    removeRunDependency('idbfs');
  });
});
