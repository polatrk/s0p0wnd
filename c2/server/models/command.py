import datetime

from sqlalchemy import ForeignKey, String
from sqlalchemy.orm import Mapped, mapped_column

from db_ext import db

class CommandModel(db.Model):
    __tablename__ = "commands"

    id: Mapped[int] = mapped_column(primary_key=True)
    machine_uuid: Mapped[int] = mapped_column(ForeignKey("machines.uuid"))
    command: Mapped[str] = mapped_column(String(100))