from typing import List

from sqlalchemy import String
from sqlalchemy.orm import Mapped, mapped_column, relationship

from db_ext import db
from .command import CommandModel

class MachineModel(db.Model):
    __tablename__ = "machines"

    id: Mapped[int] = mapped_column(primary_key=True)
    state: Mapped[str] = mapped_column(String(100))
    ip: Mapped[str] = mapped_column(String(15))
    uuid: Mapped[str] = mapped_column(String(37), unique=True)
    commands: Mapped[List["CommandModel"]] = relationship()