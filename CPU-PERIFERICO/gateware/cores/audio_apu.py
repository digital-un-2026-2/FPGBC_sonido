"""Core LiteX para el subsistema de audio (APU/PWM + amplificador TC8002D)."""

from pathlib import Path

from migen import ClockSignal, Instance, ResetSignal

from litex.gen import LiteXModule
from litex.soc.interconnect.csr import CSRField, CSRStatus, CSRStorage

RTL_DIR = Path(__file__).resolve().parents[2] / "rtl"


def audio_sources():
    """Fuentes RTL requeridas por el periférico de audio."""
    return [RTL_DIR / "audio_top.v"]


class AudioAPU(LiteXModule):
    """Periférico de audio PWM con control CSR para el SoC FPGBC."""

    def __init__(self, platform, pads, sys_clock_domain="sys"):
        # CSRs en dominio sys (coinciden con intermediario_audio.md).
        self._ctrl = CSRStorage(fields=[
            CSRField("enable",  size=1, description="Habilita el subsistema de audio."),
            CSRField("tone_en", size=1, description="Habilita la salida de tono PWM."),
            CSRField("amp_sd",  size=1, description="Control del pin de shutdown del TC8002D."),
        ])
        self._tone = CSRStorage(fields=[
            CSRField("half_period", size=24, description="Semiperíodo en ciclos de clk_sys."),
            CSRField("duty",        size=8,  description="Ciclo útil PWM (0..255)."),
        ])
        self._status = CSRStatus(fields=[
            CSRField("active", size=1, description="Indica si el bloque está habilitado."),
        ])

        # # #

        if platform is not None:
            for source in audio_sources():
                platform.add_source(str(source))

        clk_sys = ClockSignal(sys_clock_domain)
        rst_sys = ResetSignal(sys_clock_domain)

        self.specials += [
            Instance("audio_top",
                i_clk         = clk_sys,
                i_rst         = rst_sys,
                i_enable      = self._ctrl.fields.enable,
                i_tone_en     = self._ctrl.fields.tone_en,
                i_amp_sd_ctrl = self._ctrl.fields.amp_sd,
                i_half_period = self._tone.fields.half_period,
                i_duty        = self._tone.fields.duty,
                o_audio_l     = pads.audio_l,
                o_audio_r     = pads.audio_r,
                o_amp_sd      = pads.amp_sd,
            )
        ]

        self.comb += self._status.fields.active.eq(self._ctrl.fields.enable)
