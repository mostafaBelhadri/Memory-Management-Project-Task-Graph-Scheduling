/** @remark
    Il faut faire la mise à jour des fonctions suivantes
*/
void freeInt(int ** ptrI){
	free(*ptrI);
	*ptrI = NULL;
}
void freeDouble(double ** ptrD){
	free(*ptrD);
	*ptrD = NULL;
}
void free_job(job_t ** ptrJ ) {
    assert ( ptrJ && *ptrJ );
    if( (*ptrJ)->title ) free ( (*ptrJ)->title );
    free ( *ptrJ );
    *ptrJ = NULL;
}
void del_elmlist(elmlist_t ** ptrE, void (*ptrf) ()) {
  assert(ptrE && *ptrE);
  if(*ptrf) (*ptrf)(&(*ptrE)->data);
  free(*ptrE);
  *ptrE = NULL;
}


/** @note
    Pour utiliser le débogueur, il faut inscrire ce qui suit
    dans le fichier launch.json se trouvant dans le dossier .vscode

    Pusi choisir le mode "Make MPM"
*/
{
    "configurations": [
        {
            "name": " Make MPM",
            "type": "cppdbg",
            "request": "launch",
            "program": "${fileDirname}/../bin/mpm",
            "args": ["data/graph2.dta"],
            "stopAtEntry": false,
            "cwd": "${fileDirname}",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "setupCommands": [
                {
                    "description": "Activer l'impression en mode Pretty pour gdb",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                },
                {
                    "description": "Définir la version désassemblage sur Intel",
                    "text": "-gdb-set disassembly-flavor intel",
                    "ignoreFailures": true
                }
            ],
            "preLaunchTask": "make: all",
            "miDebuggerPath": "/usr/bin/gdb"
        }
    ]
    "version": "2.0.0"
}
