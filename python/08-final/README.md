# Module 08: Final Project — RAG Document Q&A

## Overview
Build a Retrieval-Augmented Generation (RAG) system: upload PDFs, chunk them, generate embeddings, and answer questions about the documents via an LLM. This combines all 7 previous modules.

## Skills Applied

| Module | Concept | Usage in this project |
|---|---|---|
| 01 | Migration basics | File I/O, `if __name__ == "__main__":` |
| 02 | Type hints + testing | `mypy --strict`, `pytest` parametrized tests |
| 03 | Dataclasses, Protocols | Document chunks, embedding models |
| 04 | Generators, decorators | Streaming text chunks, `@timer` |
| 05 | Dunder methods + pattern matching | Document chunk `__repr__`, `match` on query type |
| 06 | Async + FastAPI | Upload endpoint, streaming Q&A endpoint |
| 07 | Descriptors + metaclasses | (Optional) ORM for storing chunks |

## Architecture

```
Client → POST /upload (PDF) → chunk generator → embedding → vector store
Client → POST /query (text) → embed query → vector search → context → LLM → stream response
```

### Key Components

1. **Text chunking** (generators from Module 04) — yield overlapping chunks
2. **Embedding** (async HTTP client from Module 06) — call an embedding API
3. **Vector search** — simple cosine similarity over in-memory store
4. **RAG prompt** — combine user query + retrieved context
5. **Streaming response** — FastAPI `StreamingResponse` with `async gen`
6. **Type hints** everywhere (Module 02)
7. **Pydantic models** for request/response (Module 03)
8. **pytest integration tests** — upload a document, query it, verify answer

### Data Flow

```python
@router.post("/upload")
async def upload_document(file: UploadFile) -> dict:
    text = await file.read()
    chunks = chunk_text(text.decode())           # generator
    embeddings = await embed_chunks(chunks)       # async gather
    store_vectors(embeddings)                     # in-memory
    return {"chunks": len(chunks)}

@router.post("/query")
async def query_document(query: str) -> StreamingResponse:
    q_emb = await embed_text(query)
    results = search_vectors(q_emb, top_k=5)      # cosine similarity
    context = "\n".join(r.text for r in results)
    prompt = f"Context: {context}\n\nQuestion: {query}"
    return StreamingResponse(
        llm_stream(prompt),
        media_type="text/event-stream",
    )
```

## Project Requirements

1. FastAPI app with `POST /upload` and `POST /query`
2. Text chunking with configurable chunk size / overlap
3. In-memory vector storage with cosine similarity
4. LLM client that streams responses (mock or real)
5. Type hints throughout (pass `mypy --strict`)
6. pytest integration tests

### Exercises
1. Add persistent vector storage (SQLite + pickle)
2. Support multiple document formats (PDF, DOCX, TXT)
3. Add a `@retry` decorator for embedding API calls
4. Implement a relevance score filter
5. Add a `/documents` endpoint listing all indexed files
6. Benchmark chunking strategies (size, overlap)
