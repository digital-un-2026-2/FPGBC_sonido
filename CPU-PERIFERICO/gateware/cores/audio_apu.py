from pathlib import Path

from migen import ClockSignal, Instance, ResetSignal

from litex.gen import LiteXModule
from litex.soc.interconnect.csr import CSRField, CSRStatus, CSRStorage

RTL_DIR = Path(__file__).resolve().parents[1] / "rtl"


class AudioCSRCore(LiteXModule):
    """Núcleo LiteX de audio por PWM y control TC8002D (patrón FPGBC_pantalla)."""

    def __init__(self, platform, pads, sys_clock_domain="sys"):
        self._ctrl = CSRStorage(fields=[
            CSRField("enable",  size=1, description="Habilita el bloque de audio."),
            CSRField("tone_en", size=1, description="Habilita la salida de tono PWM."),
            CSRField("amp_sd",  size=1, description="Control de shutdown del TC8002D."),
        ])
        self._tone = CSRStorage(fields=[
            CSRField("half_period", size=24, description="Semiperíodo en ciclos de reloj."),
            CSRField("duty",        size=8,  description="Ciclo útil PWM (0..255)."),
        ])
        self._status = CSRStatus(fields=[
            CSRField("active", size=1, description="Estado activo del periférico."),
        ])

        # # #

        if platform is not None:
            platform.add_source(str(RTL_DIR / "audio_top.v"))

        self.specials += [
            Instance("audio_top",
                i_clk         = ClockSignal(sys_clock_domain),
                i_rst         = ResetSignal(sys_clock_domain),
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
