--- src/IECoreVDB/VDBObject.cpp.orig	2026-12-04 12:10:59 UTC
+++ src/IECoreVDB/VDBObject.cpp
@@ -41,6 +41,9 @@
 
 #include "openvdb/io/Stream.h"
 #include "openvdb/openvdb.h"
+#if OPENVDB_ABI_VERSION_NUMBER >= 14
+#include "openvdb/io/Codec.h"
+#endif
 
 #include "boost/iostreams/categories.hpp"
 #include "boost/iostreams/stream.hpp"
@@ -133,9 +136,12 @@
 	// note it seems fine for this file object to go out of scope
 	// and grids are still able to pull in additional grid data
 	m_lockedFile.reset( new LockedFile( new openvdb::io::File( filename ) ) );
+#if OPENVDB_LIBRARY_MAJOR_VERSION_NUMBER < 14
 	// prevents a local tmp copy of the VDB for all file sizes
 	// if this is not set then  small VDB files are copied locally before reading
+	// ( OpenVDB 14 removed delayed loading, and never makes such a copy )
 	m_lockedFile->file->setCopyMaxBytes( 0 );
+#endif
 	m_lockedFile->file->open(); //lazy loading of grid data is default enabling OPENVDB_DISABLE_DELAYED_LOAD will load the grids up front
 
 	openvdb::GridPtrVecPtr grids = m_lockedFile->file->readAllGridMetadata();
@@ -446,10 +452,27 @@
 		openvdb::io::setStreamMetadataPtr( hashStream, streamMetadata );
 
 		m_grid->writeMeta( hashStream );
+#if OPENVDB_ABI_VERSION_NUMBER >= 14
+		// Grids no longer serialise themselves, and `io::Stream` can't be used
+		// because it writes a random UUID, so use the codec for the grid type.
+		const openvdb::io::Codec *codec = openvdb::io::CodecRegistry::get( m_grid->type() );
+		if( !codec )
+		{
+			throw IECore::Exception( "VDBObject::hash : No codec for grid type " + m_grid->type() );
+		}
+		const openvdb::io::WriteOptions writeOptions;
+		codec->writeTopology( hashStream, *m_grid, writeOptions );
+		codec->writeBuffers( hashStream, *m_grid, writeOptions );
+#else
 		m_grid->writeTopology( hashStream );
 		m_grid->writeBuffers( hashStream );
+#endif
 		m_grid->writeTransform( hashStream );
 
+		// The stream is buffered, and would otherwise only write the remaining
+		// data to `h` when destroyed, after we have copied it.
+		hashStream.flush();
+
 		m_hash = h;
 		m_hashValid = true;
 	}
