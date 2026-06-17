"""RAG Q&A API — TODO: implement all sections.

FastAPI application for document upload and Q&A.
"""

from fastapi import FastAPI, UploadFile
from pydantic import BaseModel

# TODO: Import from rag module (chunk_text, MockEmbeddingProvider, VectorStore, build_prompt)


# TODO: Define Pydantic models
# - UploadResponse: filename, chunk_count
# - QueryRequest: query (str)
# - QueryResponse: answer (str)


app = FastAPI(title="RAG Document Q&A")

# TODO: Initialize global stores
# embedding_provider = MockEmbeddingProvider()
# vector_store = VectorStore()
# document_store: dict[str, str] = {}  # filename -> raw text


# TODO: Implement POST /upload
# 1. Read the uploaded file
# 2. Chunk the text
# 3. Generate embeddings for all chunks
# 4. Store chunks in vector store
# 5. Return UploadResponse


# TODO: Implement POST /query
# 1. Embed the query text
# 2. Search vector store for top-k similar chunks
# 3. Build prompt with context + query
# 4. Stream response from LLM
