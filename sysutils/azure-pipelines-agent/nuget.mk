NUGET_DISTSUBDIR?=	nuget
EXTRACT_ONLY?=		${_DISTFILES:N${_NUPKG_PREFIX}*.nupkg}

NUGET_MASTER_SITES=	https://api.nuget.org/v3-flatcontainer/%LCNAME%/%VERSION%/%LCNAME%.%VERSION%.nupkg?dummy=/
AZUREPKG_MASTER_SITES=	https://pkgs.dev.azure.com/mseng/c86767d8-af79-4303-a7e6-21da0ba435e2/_packaging/61a4ae2c-15fb-4085-b7f6-0044b9eb7b85/nuget/v3/flat2/%NAME%/%VERSION%/%NAME%.%VERSION%.nupkg?dummy=/

.for nugrp in ${NUGET_GROUPS}
.  for pkg in ${${nugrp}_NUPKGS:O}
.    for name version in ${pkg:S/:/ /g}
.      for group in nupkg_${name:S/./_/g:S/-/_/g}_${version:S/.//g:S/-//g}
MASTER_SITES+=	${${nugrp}_MASTER_SITES:S/%NAME%/${name}/g:S/%LCNAME%/${name:tl}/g:S/%VERSION%/${version}/g}:${group}
DISTFILES+=	${NUGET_DISTSUBDIR}/${name:tl}.${version:tl}.nupkg:${group}
.      endfor
.    endfor
.  endfor
.endfor
