from fastapi import APIRouter, File, UploadFile, HTTPException
from pydantic import BaseModel
from typing import List, Optional

router = APIRouter(tags=["数据库API"], prefix="/datasource")

@router.post("/check_connection")
async def read_root():
    return {"Hello": "World"}